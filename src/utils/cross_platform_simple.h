#ifndef CROSS_PLATFORM_H
#define CROSS_PLATFORM_H

#ifdef _WIN32
    #include <windows.h>
    #include <TlHelp32.h>
    #include <Psapi.h>
    #include <winternl.h>
#else
    // Linux compatibility layer
    #include <cstdio>
    #include <cstdlib>
    #include <cstring>
    #include <iostream>
    #include <cstdint>
    
    // Basic Windows types
    typedef uint32_t DWORD;
    typedef uint16_t WORD;
    typedef uint8_t BYTE;
    typedef int BOOL;
    typedef void* HANDLE;
    typedef void* HMODULE;
    typedef void* LPVOID;
    typedef const void* LPCVOID;
    typedef char* LPSTR;
    typedef const char* LPCSTR;
    typedef size_t SIZE_T;
    typedef void* PSID;
    typedef DWORD* LPDWORD;
    typedef BYTE* PBOOL;
    typedef BOOL* LPBOOL;
    typedef void* FARPROC;
    typedef void* LPTHREAD_START_ROUTINE;
    
    #define TRUE 1
    #define FALSE 0
    #define INVALID_HANDLE_VALUE ((HANDLE)-1)
    #define PROCESS_ALL_ACCESS 0x001F0FFF
    #define PROCESS_CREATE_THREAD 0x0002
    #define PROCESS_QUERY_INFORMATION 0x0400
    #define PROCESS_VM_OPERATION 0x0008
    #define PROCESS_VM_READ 0x0010
    #define PROCESS_VM_WRITE 0x0020
    #define MEM_COMMIT 0x1000
    #define MEM_RESERVE 0x2000
    #define MEM_RELEASE 0x8000
    #define PAGE_READWRITE 0x04
    #define TH32CS_SNAPPROCESS 0x00000002
    
    // Process entry structure
    typedef struct tagPROCESSENTRY32 {
        DWORD dwSize;
        DWORD cntUsage;
        DWORD th32ProcessID;
        void* th32DefaultHeapID;
        DWORD th32ModuleID;
        DWORD cntThreads;
        DWORD th32ParentProcessID;
        long pcPriClassBase;
        DWORD dwFlags;
        char szExeFile[260];
    } PROCESSENTRY32;
    
    // Mock functions
    inline DWORD GetLastError() { return 0; }
    inline BOOL CloseHandle(HANDLE) { return TRUE; }
    inline HANDLE GetCurrentProcess() { return (HANDLE)-1; }
    inline DWORD GetCurrentProcessId() { return 1234; }
    
    inline HANDLE OpenProcess(DWORD, BOOL, DWORD pid) { 
        std::cout << "[MOCK] OpenProcess: " << pid << std::endl;
        return (HANDLE)1; 
    }
    
    inline BOOL WriteProcessMemory(HANDLE, LPVOID, LPCVOID, SIZE_T, SIZE_T*) {
        std::cout << "[MOCK] WriteProcessMemory called" << std::endl;
        return TRUE;
    }
    
    inline LPVOID VirtualAllocEx(HANDLE, LPVOID, SIZE_T size, DWORD, DWORD) {
        std::cout << "[MOCK] VirtualAllocEx: " << size << " bytes" << std::endl;
        return malloc(size);
    }
    
    inline BOOL VirtualFreeEx(HANDLE, LPVOID ptr, SIZE_T, DWORD) {
        std::cout << "[MOCK] VirtualFreeEx called" << std::endl;
        if (ptr) free(ptr);
        return TRUE;
    }
    
    inline HANDLE CreateRemoteThread(HANDLE, void*, SIZE_T, LPTHREAD_START_ROUTINE, LPVOID, DWORD, LPDWORD) {
        std::cout << "[MOCK] CreateRemoteThread called" << std::endl;
        return (HANDLE)2;
    }
    
    inline HMODULE GetModuleHandleA(LPCSTR name) {
        std::cout << "[MOCK] GetModuleHandleA: " << (name ? name : "NULL") << std::endl;
        return (HMODULE)3;
    }
    
    inline FARPROC GetProcAddress(HMODULE, LPCSTR name) {
        std::cout << "[MOCK] GetProcAddress: " << (name ? name : "NULL") << std::endl;
        return (FARPROC)4;
    }
    
    inline HANDLE CreateToolhelp32Snapshot(DWORD, DWORD) {
        std::cout << "[MOCK] CreateToolhelp32Snapshot called" << std::endl;
        return (HANDLE)5;
    }
    
    inline BOOL Process32First(HANDLE, PROCESSENTRY32* pe) {
        std::cout << "[MOCK] Process32First called" << std::endl;
        if (pe) {
            strcpy(pe->szExeFile, "notepad.exe");
            pe->th32ProcessID = 1234;
        }
        return TRUE;
    }
    
    inline BOOL Process32Next(HANDLE, PROCESSENTRY32* pe) {
        std::cout << "[MOCK] Process32Next called" << std::endl;
        static int count = 0;
        count++;
        if (count > 2) return FALSE;
        
        if (pe) {
            sprintf(pe->szExeFile, "process%d.exe", count);
            pe->th32ProcessID = 1234 + count;
        }
        return TRUE;
    }
    
    inline DWORD WaitForSingleObject(HANDLE, DWORD) {
        std::cout << "[MOCK] WaitForSingleObject called" << std::endl;
        return 0;
    }
    
#endif // _WIN32

#endif // CROSS_PLATFORM_H
