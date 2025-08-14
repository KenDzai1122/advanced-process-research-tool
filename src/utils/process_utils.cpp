#include "process_utils.h"
#include "cross_platform.h"
#include <iostream>
#include <sstream>

std::vector<ProcessInfo> ProcessUtils::EnumerateProcesses() {
    std::vector<ProcessInfo> processes;
    
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) {
        return processes;
    }

    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);

    if (Process32First(hSnapshot, &pe32)) {
        do {
            ProcessInfo info;
            info.processId = pe32.th32ProcessID;
            info.processName = pe32.szExeFile;
            info.parentProcessId = pe32.th32ParentProcessID;
            info.threadCount = pe32.cntThreads;
            info.processPath = GetProcessPath(pe32.th32ProcessID);
            info.isWow64 = !IsProcess64Bit(pe32.th32ProcessID);
            info.isProtected = IsProcessProtected(pe32.th32ProcessID);
            
            processes.push_back(info);
        } while (Process32Next(hSnapshot, &pe32));
    }

    CloseHandle(hSnapshot);
    return processes;
}

ProcessInfo ProcessUtils::GetProcessInfo(DWORD processId) {
    ProcessInfo info = {};
    info.processId = processId;
    info.processName = GetProcessName(processId);
    info.processPath = GetProcessPath(processId);
    info.parentProcessId = GetParentProcessId(processId);
    info.isWow64 = !IsProcess64Bit(processId);
    info.isProtected = IsProcessProtected(processId);
    
    return info;
}

std::string ProcessUtils::GetProcessName(DWORD processId) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
    if (!hProcess) {
        return "";
    }

    char processName[MAX_PATH];
    if (GetModuleBaseNameA(hProcess, NULL, processName, MAX_PATH)) {
        CloseHandle(hProcess);
        return std::string(processName);
    }

    CloseHandle(hProcess);
    return "";
}

std::string ProcessUtils::GetProcessPath(DWORD processId) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
    if (!hProcess) {
        return "";
    }

    char processPath[MAX_PATH];
    if (GetModuleFileNameExA(hProcess, NULL, processPath, MAX_PATH)) {
        CloseHandle(hProcess);
        return std::string(processPath);
    }

    CloseHandle(hProcess);
    return "";
}

DWORD ProcessUtils::GetParentProcessId(DWORD processId) {
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) {
        return 0;
    }

    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);

    if (Process32First(hSnapshot, &pe32)) {
        do {
            if (pe32.th32ProcessID == processId) {
                CloseHandle(hSnapshot);
                return pe32.th32ParentProcessID;
            }
        } while (Process32Next(hSnapshot, &pe32));
    }

    CloseHandle(hSnapshot);
    return 0;
}

bool ProcessUtils::IsProcess64Bit(DWORD processId) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, processId);
    if (!hProcess) {
        return false;
    }

    BOOL isWow64 = FALSE;
    IsWow64Process(hProcess, &isWow64);
    CloseHandle(hProcess);

    // If it's WOW64, it's a 32-bit process on 64-bit Windows
    // If it's not WOW64 on a 64-bit system, it's 64-bit
    // If it's not WOW64 on a 32-bit system, it's 32-bit
    BOOL isSystemWow64 = FALSE;
    IsWow64Process(GetCurrentProcess(), &isSystemWow64);
    
    return !isWow64 && isSystemWow64;
}

bool ProcessUtils::IsProcessProtected(DWORD processId) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!hProcess) {
        return true; // Assume protected if we can't open it
    }

    // Try to get extended information
    PROCESS_EXTENDED_BASIC_INFORMATION extendedInfo = {};
    extendedInfo.Size = sizeof(extendedInfo);
    
    typedef NTSTATUS (WINAPI *pNtQueryInformationProcess)(
        HANDLE ProcessHandle,
        ULONG ProcessInformationClass,
        PVOID ProcessInformation,
        ULONG ProcessInformationLength,
        PULONG ReturnLength
    );
    
    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    pNtQueryInformationProcess NtQueryInformationProcess = 
        (pNtQueryInformationProcess)GetProcAddress(hNtdll, "NtQueryInformationProcess");
    
    if (NtQueryInformationProcess) {
        NTSTATUS status = NtQueryInformationProcess(
            hProcess,
            ProcessBasicInformation, // 0
            &extendedInfo,
            sizeof(extendedInfo),
            NULL
        );
        
        CloseHandle(hProcess);
        return extendedInfo.IsProtectedProcess || extendedInfo.IsWow64Process;
    }

    CloseHandle(hProcess);
    return false;
}

std::vector<DWORD> ProcessUtils::GetProcessThreads(DWORD processId) {
    std::vector<DWORD> threads;
    
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) {
        return threads;
    }

    THREADENTRY32 te32;
    te32.dwSize = sizeof(THREADENTRY32);

    if (Thread32First(hSnapshot, &te32)) {
        do {
            if (te32.th32OwnerProcessID == processId) {
                threads.push_back(te32.th32ThreadID);
            }
        } while (Thread32Next(hSnapshot, &te32));
    }

    CloseHandle(hSnapshot);
    return threads;
}

std::vector<HMODULE> ProcessUtils::GetProcessModules(DWORD processId) {
    std::vector<HMODULE> modules;
    
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
    if (!hProcess) {
        return modules;
    }

    HMODULE hMods[1024];
    DWORD cbNeeded;

    if (EnumProcessModules(hProcess, hMods, sizeof(hMods), &cbNeeded)) {
        DWORD numModules = cbNeeded / sizeof(HMODULE);
        for (DWORD i = 0; i < numModules; i++) {
            modules.push_back(hMods[i]);
        }
    }

    CloseHandle(hProcess);
    return modules;
}

bool ProcessUtils::IsProcessElevated(DWORD processId) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, processId);
    if (!hProcess) {
        return false;
    }

    HANDLE hToken;
    if (!OpenProcessToken(hProcess, TOKEN_QUERY, &hToken)) {
        CloseHandle(hProcess);
        return false;
    }

    TOKEN_ELEVATION elevation;
    DWORD dwSize;
    if (!GetTokenInformation(hToken, TokenElevation, &elevation, sizeof(elevation), &dwSize)) {
        CloseHandle(hToken);
        CloseHandle(hProcess);
        return false;
    }

    CloseHandle(hToken);
    CloseHandle(hProcess);
    return elevation.TokenIsElevated;
}

std::string ProcessUtils::GetProcessIntegrityLevel(DWORD processId) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, processId);
    if (!hProcess) {
        return "Unknown";
    }

    HANDLE hToken;
    if (!OpenProcessToken(hProcess, TOKEN_QUERY, &hToken)) {
        CloseHandle(hProcess);
        return "Unknown";
    }

    DWORD dwSize;
    GetTokenInformation(hToken, TokenIntegrityLevel, NULL, 0, &dwSize);
    
    PTOKEN_MANDATORY_LABEL pTIL = (PTOKEN_MANDATORY_LABEL)malloc(dwSize);
    if (!GetTokenInformation(hToken, TokenIntegrityLevel, pTIL, dwSize, &dwSize)) {
        free(pTIL);
        CloseHandle(hToken);
        CloseHandle(hProcess);
        return "Unknown";
    }

    DWORD dwIntegrityLevel = *GetSidSubAuthority(pTIL->Label.Sid, 
        (DWORD)(UCHAR)(*GetSidSubAuthorityCount(pTIL->Label.Sid) - 1));

    std::string level;
    if (dwIntegrityLevel >= SECURITY_MANDATORY_SYSTEM_RID) {
        level = "System";
    } else if (dwIntegrityLevel >= SECURITY_MANDATORY_HIGH_RID) {
        level = "High";
    } else if (dwIntegrityLevel >= SECURITY_MANDATORY_MEDIUM_RID) {
        level = "Medium";
    } else if (dwIntegrityLevel >= SECURITY_MANDATORY_LOW_RID) {
        level = "Low";
    } else {
        level = "Untrusted";
    }

    free(pTIL);
    CloseHandle(hToken);
    CloseHandle(hProcess);
    return level;
}

SIZE_T ProcessUtils::GetProcessMemoryUsage(DWORD processId) {
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
    if (!hProcess) {
        return 0;
    }

    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc))) {
        CloseHandle(hProcess);
        return pmc.WorkingSetSize;
    }

    CloseHandle(hProcess);
    return 0;
}

bool ProcessUtils::HasDebugPrivilege() {
    HANDLE hToken;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
        return false;
    }

    LUID luid;
    if (!LookupPrivilegeValueA(NULL, SE_DEBUG_NAME, &luid)) {
        CloseHandle(hToken);
        return false;
    }

    PRIVILEGE_SET privs;
    privs.PrivilegeCount = 1;
    privs.Control = PRIVILEGE_SET_ALL_NECESSARY;
    privs.Privilege[0].Luid = luid;
    privs.Privilege[0].Attributes = SE_PRIVILEGE_ENABLED;

    BOOL hasPrivilege;
    if (!PrivilegeCheck(hToken, &privs, &hasPrivilege)) {
        CloseHandle(hToken);
        return false;
    }

    CloseHandle(hToken);
    return hasPrivilege;
}

bool ProcessUtils::EnablePrivilege(const std::string& privilegeName) {
    HANDLE hToken;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken)) {
        return false;
    }

    TOKEN_PRIVILEGES tp;
    tp.PrivilegeCount = 1;
    LookupPrivilegeValueA(NULL, privilegeName.c_str(), &tp.Privileges[0].Luid);
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

    bool result = AdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(tp), NULL, NULL);
    CloseHandle(hToken);
    
    return result && (GetLastError() != ERROR_NOT_ALL_ASSIGNED);
}

bool ProcessUtils::IsRunningAsAdmin() {
    BOOL isAdmin = FALSE;
    PSID adminGroup = NULL;
    SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;

    if (AllocateAndInitializeSid(&ntAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID,
        DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminGroup)) {
        CheckTokenMembership(NULL, adminGroup, &isAdmin);
        FreeSid(adminGroup);
    }

    return isAdmin;
}

std::string ProcessUtils::GetCurrentUserName() {
    char username[256];
    DWORD size = sizeof(username);
    if (GetUserNameA(username, &size)) {
        return std::string(username);
    }
    return "";
}

std::string ProcessUtils::WideStringToString(const std::wstring& wstr) {
    if (wstr.empty()) return std::string();
    
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
    std::string strTo(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &strTo[0], size_needed, NULL, NULL);
    return strTo;
}

std::wstring ProcessUtils::StringToWideString(const std::string& str) {
    if (str.empty()) return std::wstring();
    
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), NULL, 0);
    std::wstring wstrTo(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstrTo[0], size_needed);
    return wstrTo;
}
