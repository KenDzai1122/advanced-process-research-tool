#include "dll_injector.h"
#include <iostream>

DLLInjector::DLLInjector() {
    std::cout << "[DLL_INJECTOR] Initializing DLL Injector" << std::endl;
}

DLLInjector::~DLLInjector() {
    // Destructor
}

bool DLLInjector::InjectViaCreateRemoteThread(DWORD processId, const std::string& dllPath) {
#ifdef _WIN32
    // Windows implementation here
    HANDLE hProcess = GetProcessHandle(processId);
    if (!hProcess) {
        LogError("Failed to open target process");
        return false;
    }

    // Allocate memory in target process for DLL path
    LPVOID pDllPath = AllocateMemoryInProcess(hProcess, dllPath.size() + 1);
    if (!pDllPath) {
        CloseHandle(hProcess);
        return false;
    }

    // Write DLL path to allocated memory
    if (!WriteMemoryToProcess(hProcess, pDllPath, dllPath.c_str(), dllPath.size() + 1)) {
        VirtualFreeEx(hProcess, pDllPath, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return false;
    }

    // Get address of LoadLibraryA
    HMODULE hKernel32 = GetModuleHandleA("kernel32.dll");
    FARPROC pLoadLibraryA = GetProcAddress(hKernel32, "LoadLibraryA");

    // Create remote thread to execute LoadLibraryA
    HANDLE hThread = CreateRemoteThread(
        hProcess,
        NULL,
        0,
        (LPTHREAD_START_ROUTINE)pLoadLibraryA,
        pDllPath,
        0,
        NULL
    );

    bool success = (hThread != NULL);
    
    if (hThread) {
        WaitForSingleObject(hThread, INFINITE);
        CloseHandle(hThread);
    }

    VirtualFreeEx(hProcess, pDllPath, 0, MEM_RELEASE);
    CloseHandle(hProcess);
    
    return success;
#else
    std::cout << "[MOCK] CreateRemoteThread injection simulated for PID: " << processId << " DLL: " << dllPath << std::endl;
    return true;
#endif
}

bool DLLInjector::InjectViaManualMapping(DWORD processId, const std::string& dllPath) {
#ifdef _WIN32
    // Windows implementation
    std::cout << "[INJECT] Manual mapping: " << dllPath << " into PID: " << processId << std::endl;
    return false; // Simplified for cross-platform
#else
    std::cout << "[MOCK] Manual mapping simulated for PID: " << processId << " DLL: " << dllPath << std::endl;
    return true;
#endif
}

bool DLLInjector::InjectViaQueueUserAPC(DWORD processId, const std::string& dllPath) {
#ifdef _WIN32
    // Windows implementation
    std::cout << "[INJECT] QueueUserAPC: " << dllPath << " into PID: " << processId << std::endl;
    return false; // Simplified for cross-platform
#else
    std::cout << "[MOCK] QueueUserAPC injection simulated for PID: " << processId << " DLL: " << dllPath << std::endl;
    return true;
#endif
}

DWORD DLLInjector::GetProcessIdByName(const std::string& processName) {
#ifdef _WIN32
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) {
        return 0;
    }

    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);

    if (!Process32First(hSnapshot, &pe32)) {
        CloseHandle(hSnapshot);
        return 0;
    }

    do {
        if (processName == pe32.szExeFile) {
            CloseHandle(hSnapshot);
            return pe32.th32ProcessID;
        }
    } while (Process32Next(hSnapshot, &pe32));

    CloseHandle(hSnapshot);
    return 0;
#else
    std::cout << "[MOCK] GetProcessIdByName: " << processName << " -> returning fake PID 1234" << std::endl;
    return 1234; // Mock PID
#endif
}

std::vector<DWORD> DLLInjector::GetAllProcessIds(const std::string& processName) {
    std::vector<DWORD> processIds;
#ifdef _WIN32
    // Windows implementation
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    
    if (hSnapshot == INVALID_HANDLE_VALUE) {
        return processIds;
    }

    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);

    if (Process32First(hSnapshot, &pe32)) {
        do {
            if (processName == pe32.szExeFile) {
                processIds.push_back(pe32.th32ProcessID);
            }
        } while (Process32Next(hSnapshot, &pe32));
    }

    CloseHandle(hSnapshot);
#else
    std::cout << "[MOCK] GetAllProcessIds: " << processName << std::endl;
    processIds.push_back(1234);
    processIds.push_back(5678);
#endif
    return processIds;
}

bool DLLInjector::IsProcessRunning(DWORD processId) {
#ifdef _WIN32
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, processId);
    if (hProcess) {
        DWORD exitCode;
        GetExitCodeProcess(hProcess, &exitCode);
        CloseHandle(hProcess);
        return (exitCode == STILL_ACTIVE);
    }
    return false;
#else
    std::cout << "[MOCK] IsProcessRunning: " << processId << " -> true" << std::endl;
    return true;
#endif
}

HANDLE DLLInjector::GetProcessHandle(DWORD processId) {
    return OpenProcess(
        PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION | 
        PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ,
        FALSE,
        processId
    );
}

bool DLLInjector::WriteMemoryToProcess(HANDLE hProcess, LPVOID address, const void* data, SIZE_T size) {
    SIZE_T bytesWritten = 0;
    return WriteProcessMemory(hProcess, address, data, size, &bytesWritten) && (bytesWritten == size);
}

LPVOID DLLInjector::AllocateMemoryInProcess(HANDLE hProcess, SIZE_T size) {
    return VirtualAllocEx(hProcess, NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
}

void DLLInjector::LogError(const std::string& message) {
    std::cerr << "[ERROR] " << message << " (Error Code: " << GetLastError() << ")" << std::endl;
}
