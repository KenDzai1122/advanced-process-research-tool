#include "utils/cross_platform_simple.h"
#include "injection/dll_injector.h"
#include <iostream>
#include <string>
#include <vector>
#include <memory>

class ProcessResearchTool {
private:
    std::unique_ptr<DLLInjector> m_injector;

public:
    ProcessResearchTool() {
        m_injector = std::make_unique<DLLInjector>();
    }

    void PrintBanner() {
        std::cout << R"(
╔═══════════════════════════════════════════════════════════╗
║            PROCESS RESEARCH TOOL - Linux Build           ║
║                   Educational Purpose Only               ║
╚═══════════════════════════════════════════════════════════╝
)" << std::endl;
    }

    void ShowMainMenu() {
        std::cout << "\n=== Main Menu ===" << std::endl;
        std::cout << "1. Basic DLL Injection" << std::endl;
        std::cout << "2. Process Information" << std::endl;
        std::cout << "3. Exit" << std::endl;
        std::cout << "Choice: ";
    }

    void HandleDLLInjection() {
        std::string processName;
        std::string dllPath;
        
        std::cout << "\n=== DLL Injection ===" << std::endl;
        std::cout << "Target process name: ";
        std::cin >> processName;
        std::cout << "DLL path: ";
        std::cin >> dllPath;
        
        DWORD pid = m_injector->GetProcessIdByName(processName);
        if (pid != 0) {
            std::cout << "Found process: " << processName << " (PID: " << pid << ")" << std::endl;
            
            bool result = m_injector->InjectViaCreateRemoteThread(pid, dllPath);
            std::cout << "Injection result: " << (result ? "SUCCESS" : "FAILED") << std::endl;
        } else {
            std::cout << "Process not found: " << processName << std::endl;
        }
    }

    void HandleProcessInfo() {
        std::string processName;
        std::cout << "\n=== Process Information ===" << std::endl;
        std::cout << "Process name: ";
        std::cin >> processName;
        
        auto pids = m_injector->GetAllProcessIds(processName);
        std::cout << "Found " << pids.size() << " instances:" << std::endl;
        
        for (const auto& pid : pids) {
            std::cout << "  PID: " << pid;
            std::cout << " (Running: " << (m_injector->IsProcessRunning(pid) ? "Yes" : "No") << ")";
            std::cout << std::endl;
        }
    }

    void Run() {
        PrintBanner();
        
        int choice;
        while (true) {
            ShowMainMenu();
            std::cin >> choice;
            
            switch (choice) {
                case 1:
                    HandleDLLInjection();
                    break;
                case 2:
                    HandleProcessInfo();
                    break;
                case 3:
                    std::cout << "Exiting..." << std::endl;
                    return;
                default:
                    std::cout << "Invalid choice!" << std::endl;
                    break;
            }
        }
    }
};

int main() {
    try {
        ProcessResearchTool tool;
        tool.Run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
