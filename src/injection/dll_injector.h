#ifndef DLL_INJECTOR_H
#define DLL_INJECTOR_H

#include "../utils/cross_platform_simple.h"
#include <string>
#include <vector>

class DLLInjector {
public:
    DLLInjector();
    ~DLLInjector();
    
    // DLL Injection Methods
    bool InjectViaCreateRemoteThread(DWORD processId, const std::string& dllPath);
    bool InjectViaSetWindowsHookEx(DWORD processId, const std::string& dllPath);
    bool InjectViaManualMapping(DWORD processId, const std::string& dllPath);
    bool InjectViaProcessHollowing(const std::string& targetPath, const std::string& dllPath);
    
    // Advanced injection techniques
    bool InjectViaQueueUserAPC(DWORD processId, const std::string& dllPath);
    bool InjectViaReflectiveDLL(DWORD processId, const std::vector<BYTE>& dllData);
    
    // Utility functions
    DWORD GetProcessIdByName(const std::string& processName);
    std::vector<DWORD> GetAllProcessIds(const std::string& processName);
    bool IsProcessRunning(DWORD processId);
    
private:
    HANDLE GetProcessHandle(DWORD processId);
    bool WriteMemoryToProcess(HANDLE hProcess, LPVOID address, const void* data, SIZE_T size);
    LPVOID AllocateMemoryInProcess(HANDLE hProcess, SIZE_T size);
    void LogError(const std::string& message);
};

#endif // DLL_INJECTOR_H
