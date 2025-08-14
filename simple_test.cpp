#include "src/utils/cross_platform_simple.h"
#include "src/injection/dll_injector.h"
#include <iostream>

int main() {
    std::cout << "Testing cross-platform build..." << std::endl;
    
    // Test DLL Injector
    DLLInjector injector;
    DWORD pid = injector.GetProcessIdByName("test.exe");
    std::cout << "Found PID: " << pid << std::endl;
    
    bool result = injector.InjectViaCreateRemoteThread(pid, "test.dll");
    std::cout << "Injection result: " << (result ? "SUCCESS" : "FAILED") << std::endl;
    
    return 0;
}
