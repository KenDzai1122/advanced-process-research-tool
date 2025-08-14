#include <windows.h>
#include <iostream>

// Entry point for injected DLL
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
        case DLL_PROCESS_ATTACH: {
            // Allocate console for output
            AllocConsole();
            freopen_s((FILE**)stdout, "CONOUT$", "w", stdout);
            freopen_s((FILE**)stderr, "CONOUT$", "w", stderr);
            freopen_s((FILE**)stdin, "CONIN$", "r", stdin);
            
            std::cout << "[INJECTED DLL] Successfully injected into process!" << std::endl;
            std::cout << "[INJECTED DLL] Process ID: " << GetCurrentProcessId() << std::endl;
            std::cout << "[INJECTED DLL] Thread ID: " << GetCurrentThreadId() << std::endl;
            
            // Get process name
            char processName[MAX_PATH];
            GetModuleFileNameA(NULL, processName, MAX_PATH);
            std::cout << "[INJECTED DLL] Process Path: " << processName << std::endl;
            
            // Example: Hook a function in the target process
            HMODULE hUser32 = GetModuleHandleA("user32.dll");
            if (hUser32) {
                std::cout << "[INJECTED DLL] User32.dll base: 0x" << std::hex << (uintptr_t)hUser32 << std::endl;
            }
            
            break;
        }
        case DLL_THREAD_ATTACH:
            std::cout << "[INJECTED DLL] New thread attached: " << GetCurrentThreadId() << std::endl;
            break;
        case DLL_THREAD_DETACH:
            std::cout << "[INJECTED DLL] Thread detached: " << GetCurrentThreadId() << std::endl;
            break;
        case DLL_PROCESS_DETACH:
            std::cout << "[INJECTED DLL] DLL being unloaded from process" << std::endl;
            FreeConsole();
            break;
    }
    return TRUE;
}

// Export function that can be called from injector
extern "C" __declspec(dllexport) void InjectedFunction() {
    std::cout << "[INJECTED DLL] InjectedFunction called!" << std::endl;
    MessageBoxA(NULL, "DLL Function Called Successfully!", "Injection Success", MB_OK | MB_ICONINFORMATION);
}

// Example hook function
extern "C" __declspec(dllexport) void InstallHooks() {
    std::cout << "[INJECTED DLL] Installing hooks..." << std::endl;
    
    // Example: Hook MessageBoxA
    HMODULE hUser32 = GetModuleHandleA("user32.dll");
    if (hUser32) {
        FARPROC pMessageBoxA = GetProcAddress(hUser32, "MessageBoxA");
        if (pMessageBoxA) {
            std::cout << "[INJECTED DLL] Found MessageBoxA at: 0x" << std::hex << (uintptr_t)pMessageBoxA << std::endl;
            // Hook installation code would go here
        }
    }
}

// Function to demonstrate memory patching
extern "C" __declspec(dllexport) void PatchTargetFunction() {
    std::cout << "[INJECTED DLL] Attempting to patch target function..." << std::endl;
    
    // Example: Find and patch a specific function
    HMODULE hModule = GetModuleHandleA(NULL); // Main executable
    if (hModule) {
        std::cout << "[INJECTED DLL] Main module base: 0x" << std::hex << (uintptr_t)hModule << std::endl;
        
        // In a real scenario, you would:
        // 1. Parse PE headers to find the function
        // 2. Change memory protection
        // 3. Apply the patch
        // 4. Restore memory protection
    }
}
