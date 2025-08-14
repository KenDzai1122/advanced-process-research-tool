#ifndef PROCESS_UTILS_H
#define PROCESS_UTILS_H

#include "cross_platform.h"
#include <string>
#include <vector>

struct ProcessInfo {
    DWORD processId;
    std::string processName;
    std::string processPath;
    DWORD parentProcessId;
    DWORD threadCount;
    bool isWow64;
    bool isProtected;
};

class ProcessUtils {
public:
    static std::vector<ProcessInfo> EnumerateProcesses();
    static ProcessInfo GetProcessInfo(DWORD processId);
    static std::string GetProcessName(DWORD processId);
    static std::string GetProcessPath(DWORD processId);
    static DWORD GetParentProcessId(DWORD processId);
    static bool IsProcess64Bit(DWORD processId);
    static bool IsProcessProtected(DWORD processId);
    static std::vector<DWORD> GetProcessThreads(DWORD processId);
    static std::vector<HMODULE> GetProcessModules(DWORD processId);
    static bool IsProcessElevated(DWORD processId);
    static std::string GetProcessIntegrityLevel(DWORD processId);
    
    // Memory utilities
    static SIZE_T GetProcessMemoryUsage(DWORD processId);
    static std::vector<MEMORY_BASIC_INFORMATION> GetProcessMemoryRegions(DWORD processId);
    
    // Security utilities
    static bool HasDebugPrivilege();
    static bool EnablePrivilege(const std::string& privilegeName);
    static std::string GetCurrentUserName();
    static bool IsRunningAsAdmin();
    
private:
    static std::string WideStringToString(const std::wstring& wstr);
    static std::wstring StringToWideString(const std::string& str);
};

#endif // PROCESS_UTILS_H
