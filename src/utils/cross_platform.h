#ifndef CROSS_PLATFORM_H
#define CROSS_PLATFORM_H

// Cross-platform compatibility layer for development on Linux
// This allows building and testing core logic on non-Windows systems

#ifdef _WIN32
    // Windows includes
    #include <windows.h>
    #include <TlHelp32.h>
    #include <Psapi.h>
    #include <winternl.h>
    #include <winsvc.h>
    #include <winioctl.h>
    #include <wincrypt.h>
#else
    // Linux/Unix compatibility layer
    #include <stdint.h>
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/stat.h>
    #include <fcntl.h>
    #include <dlfcn.h>
    #include <cstring>
    #include <cstdlib>
    #include <cstdio>
    #include <ctime>
    #include <cwchar>
    
    // Windows types emulation
    typedef uint32_t DWORD;
    typedef uint16_t WORD;
    typedef uint8_t BYTE;
    typedef int BOOL;
    typedef int LONG;
    typedef long LONG_PTR;
    typedef void* PVOID;
    typedef void* LPVOID;
    typedef const void* LPCVOID;
    typedef char* LPSTR;
    typedef const char* LPCSTR;
    typedef char* LPBYTE;
    typedef DWORD* LPDWORD;
    typedef WORD* LPWORD;
    typedef void* HANDLE;
    typedef void* HMODULE;
    typedef void* HKEY;
    typedef void* FARPROC;
    typedef void* SC_HANDLE;
    typedef size_t SIZE_T;
    typedef uint64_t ULONG64;
    typedef uint64_t UINT64;
    typedef unsigned long ULONG;
    typedef unsigned short USHORT;
    typedef unsigned int UINT;
    typedef wchar_t* PWSTR;
    typedef wchar_t* LPWSTR;
    typedef const wchar_t* LPCWSTR;
    typedef void* HWND;
    typedef long NTSTATUS;
    typedef unsigned long ULONG_PTR;
    typedef void* PAPCFUNC;
    typedef void* LPTHREAD_START_ROUTINE;
    typedef void* PUSER_THREAD_START_ROUTINE;
    
    // Windows constants
    #define TRUE 1
    #define FALSE 0
    #undef NULL
    #define NULL nullptr
    #define INVALID_HANDLE_VALUE ((HANDLE)-1)
    #define MAX_PATH 260
    #define ERROR_SUCCESS 0L
    #define ERROR_NOT_ALL_ASSIGNED 1300L
    #define ERROR_SERVICE_ALREADY_RUNNING 1056L
    
    // Process access rights
    #define PROCESS_ALL_ACCESS 0x001F0FFF
    #define PROCESS_CREATE_THREAD 0x0002
    #define PROCESS_QUERY_INFORMATION 0x0400
    #define PROCESS_QUERY_LIMITED_INFORMATION 0x1000
    #define PROCESS_VM_OPERATION 0x0008
    #define PROCESS_VM_READ 0x0010
    #define PROCESS_VM_WRITE 0x0020
    
    // Thread access rights
    #define THREAD_ALL_ACCESS 0x001F03FF
    #define THREAD_SET_CONTEXT 0x0010
    
    // Memory allocation
    #define MEM_COMMIT 0x1000
    #define MEM_RESERVE 0x2000
    #define MEM_RELEASE 0x8000
    #define MEM_DECOMMIT 0x4000
    #define PAGE_READWRITE 0x04
    #define PAGE_EXECUTE_READWRITE 0x40
    #define PAGE_READONLY 0x02
    
    // Registry access
    #define KEY_SET_VALUE 0x0002
    #define REG_DWORD 4
    #define HKEY_LOCAL_MACHINE ((HKEY)0x80000002)
    
    // Service control
    #define SC_MANAGER_CREATE_SERVICE 0x0002
    #define SC_MANAGER_CONNECT 0x0001
    #define SERVICE_START 0x0010
    #define SERVICE_STOP 0x0020
    #define DELETE 0x00010000
    #define SERVICE_KERNEL_DRIVER 0x00000001
    #define SERVICE_DEMAND_START 0x00000003
    #define SERVICE_ERROR_IGNORE 0x00000000
    #define SERVICE_CONTROL_STOP 0x00000001
    
    // File access
    #define GENERIC_READ 0x80000000
    #define GENERIC_WRITE 0x40000000
    #define FILE_SHARE_READ 0x00000001
    #define OPEN_EXISTING 3
    #define CREATE_ALWAYS 2
    #define FILE_ATTRIBUTE_NORMAL 0x80
    
    // Token access
    #define TOKEN_ADJUST_PRIVILEGES 0x0020
    #define TOKEN_QUERY 0x0008
    #define SE_PRIVILEGE_ENABLED 0x00000002
    
    // Process creation
    #define CREATE_SUSPENDED 0x00000004
    
    // PE structures (simplified)
    #define IMAGE_DOS_SIGNATURE 0x5A4D
    #define IMAGE_NT_SIGNATURE 0x00004550
    #define IMAGE_DIRECTORY_ENTRY_EXPORT 0
    
    typedef struct _IMAGE_DOS_HEADER {
        WORD e_magic;
        WORD e_cblp;
        WORD e_cp;
        WORD e_cres;
        WORD e_cparhdr;
        WORD e_minalloc;
        WORD e_maxalloc;
        WORD e_ss;
        WORD e_sp;
        WORD e_csum;
        WORD e_ip;
        WORD e_cs;
        WORD e_lfarlc;
        WORD e_ovno;
        WORD e_res[4];
        WORD e_oemid;
        WORD e_oeminfo;
        WORD e_res2[10];
        LONG e_lfanew;
    } IMAGE_DOS_HEADER, *PIMAGE_DOS_HEADER;
    
    typedef struct _IMAGE_FILE_HEADER {
        WORD Machine;
        WORD NumberOfSections;
        DWORD TimeDateStamp;
        DWORD PointerToSymbolTable;
        DWORD NumberOfSymbols;
        WORD SizeOfOptionalHeader;
        WORD Characteristics;
    } IMAGE_FILE_HEADER, *PIMAGE_FILE_HEADER;
    
    typedef struct _IMAGE_DATA_DIRECTORY {
        DWORD VirtualAddress;
        DWORD Size;
    } IMAGE_DATA_DIRECTORY, *PIMAGE_DATA_DIRECTORY;
    
    typedef struct _IMAGE_OPTIONAL_HEADER64 {
        WORD Magic;
        BYTE MajorLinkerVersion;
        BYTE MinorLinkerVersion;
        DWORD SizeOfCode;
        DWORD SizeOfInitializedData;
        DWORD SizeOfUninitializedData;
        DWORD AddressOfEntryPoint;
        DWORD BaseOfCode;
        ULONG64 ImageBase;
        DWORD SectionAlignment;
        DWORD FileAlignment;
        WORD MajorOperatingSystemVersion;
        WORD MinorOperatingSystemVersion;
        WORD MajorImageVersion;
        WORD MinorImageVersion;
        WORD MajorSubsystemVersion;
        WORD MinorSubsystemVersion;
        DWORD Win32VersionValue;
        DWORD SizeOfImage;
        DWORD SizeOfHeaders;
        DWORD CheckSum;
        WORD Subsystem;
        WORD DllCharacteristics;
        ULONG64 SizeOfStackReserve;
        ULONG64 SizeOfStackCommit;
        ULONG64 SizeOfHeapReserve;
        ULONG64 SizeOfHeapCommit;
        DWORD LoaderFlags;
        DWORD NumberOfRvaAndSizes;
        IMAGE_DATA_DIRECTORY DataDirectory[16];
    } IMAGE_OPTIONAL_HEADER64, *PIMAGE_OPTIONAL_HEADER64;
    
    typedef struct _IMAGE_NT_HEADERS64 {
        DWORD Signature;
        IMAGE_FILE_HEADER FileHeader;
        IMAGE_OPTIONAL_HEADER64 OptionalHeader;
    } IMAGE_NT_HEADERS64, *PIMAGE_NT_HEADERS64;
    
    typedef IMAGE_NT_HEADERS64 IMAGE_NT_HEADERS;
    typedef PIMAGE_NT_HEADERS64 PIMAGE_NT_HEADERS;
    
    typedef struct _IMAGE_SECTION_HEADER {
        BYTE Name[8];
        union {
            DWORD PhysicalAddress;
            DWORD VirtualSize;
        } Misc;
        DWORD VirtualAddress;
        DWORD SizeOfRawData;
        DWORD PointerToRawData;
        DWORD PointerToRelocations;
        DWORD PointerToLinenumbers;
        WORD NumberOfRelocations;
        WORD NumberOfLinenumbers;
        DWORD Characteristics;
    } IMAGE_SECTION_HEADER, *PIMAGE_SECTION_HEADER;
    
    // Function stubs for cross-platform compatibility
    inline DWORD GetLastError() { return 0; }
    inline BOOL CloseHandle(HANDLE) { return TRUE; }
    inline DWORD GetTickCount() { return time(nullptr); }
    inline void Sleep(DWORD ms) { usleep(ms * 1000); }
    inline HANDLE GetCurrentProcess() { return (HANDLE)-1; }
    inline HANDLE GetCurrentThread() { return (HANDLE)-2; }
    inline DWORD GetCurrentProcessId() { return getpid(); }
    inline DWORD GetCurrentThreadId() { return 0; }
    
    // Mock Windows API functions (return success/simulate behavior)
    inline HANDLE OpenProcess(DWORD, BOOL, DWORD) { 
        printf("[MOCK] OpenProcess called\n");
        return (HANDLE)1; 
    }
    
    inline BOOL WriteProcessMemory(HANDLE, LPVOID, LPCVOID, SIZE_T, SIZE_T*) {
        printf("[MOCK] WriteProcessMemory called\n");
        return TRUE;
    }
    
    inline BOOL ReadProcessMemory(HANDLE, LPCVOID, LPVOID, SIZE_T, SIZE_T*) {
        printf("[MOCK] ReadProcessMemory called\n");
        return TRUE;
    }
    
    inline LPVOID VirtualAllocEx(HANDLE, LPVOID, SIZE_T, DWORD, DWORD) {
        printf("[MOCK] VirtualAllocEx called\n");
        return malloc(4096);
    }
    
    inline BOOL VirtualFreeEx(HANDLE, LPVOID ptr, SIZE_T, DWORD) {
        printf("[MOCK] VirtualFreeEx called\n");
        if (ptr) free(ptr);
        return TRUE;
    }
    
    inline HANDLE CreateRemoteThread(HANDLE, void*, SIZE_T, LPTHREAD_START_ROUTINE, LPVOID, DWORD, LPDWORD) {
        printf("[MOCK] CreateRemoteThread called\n");
        return (HANDLE)2;
    }
    
    inline HMODULE GetModuleHandleA(LPCSTR) {
        printf("[MOCK] GetModuleHandleA called\n");
        return (HMODULE)3;
    }
    
    inline FARPROC GetProcAddress(HMODULE, LPCSTR) {
        printf("[MOCK] GetProcAddress called\n");
        return (FARPROC)4;
    }
    
    // Add more mock functions as needed...
    
    // Additional Windows API functions and constants for process enumeration
    #define TH32CS_SNAPPROCESS    0x00000002
    #define TH32CS_SNAPTHREAD     0x00000004
    #define STILL_ACTIVE          259

    // Token access rights
    #define TOKEN_QUERY           0x0008
    #define TOKEN_ADJUST_PRIVILEGES 0x0020

    // Security constants
    #define SECURITY_MANDATORY_SYSTEM_RID    0x4000
    #define SECURITY_MANDATORY_HIGH_RID      0x3000
    #define SECURITY_MANDATORY_MEDIUM_RID    0x2000
    #define SECURITY_MANDATORY_LOW_RID       0x1000

    #define DOMAIN_ALIAS_RID_ADMINS          0x00000220
    #define SECURITY_BUILTIN_DOMAIN_RID      0x00000020
    #define SE_DEBUG_NAME                    "SeDebugPrivilege"
    #define PRIVILEGE_SET_ALL_NECESSARY      1

    // Code page constants
    #define CP_UTF8                          65001

    // Process entry structure
    typedef struct tagPROCESSENTRY32 {
        DWORD     dwSize;
        DWORD     cntUsage;
        DWORD     th32ProcessID;
        ULONG_PTR th32DefaultHeapID;
        DWORD     th32ModuleID;
        DWORD     cntThreads;
        DWORD     th32ParentProcessID;
        LONG      pcPriClassBase;
        DWORD     dwFlags;
        char      szExeFile[260];
    } PROCESSENTRY32;

    // Thread entry structure
    typedef struct tagTHREADENTRY32 {
        DWORD dwSize;
        DWORD cntUsage;
        DWORD th32ThreadID;
        DWORD th32OwnerProcessID;
        LONG  tpBasePri;
        LONG  tpDeltaPri;
        DWORD dwFlags;
    } THREADENTRY32;

    // Token structures
    typedef struct _TOKEN_ELEVATION {
        DWORD TokenIsElevated;
    } TOKEN_ELEVATION;

    typedef struct _LUID {
        DWORD LowPart;
        LONG  HighPart;
    } LUID;

    typedef struct _LUID_AND_ATTRIBUTES {
        LUID  Luid;
        DWORD Attributes;
    } LUID_AND_ATTRIBUTES;

    typedef struct _TOKEN_PRIVILEGES {
        DWORD PrivilegeCount;
        LUID_AND_ATTRIBUTES Privileges[1];
    } TOKEN_PRIVILEGES;

    typedef struct _PRIVILEGE_SET {
        DWORD PrivilegeCount;
        DWORD Control;
        LUID_AND_ATTRIBUTES Privilege[1];
    } PRIVILEGE_SET;

    typedef struct _SID_IDENTIFIER_AUTHORITY {
        BYTE Value[6];
    } SID_IDENTIFIER_AUTHORITY;

    typedef struct _SID_AND_ATTRIBUTES {
        PSID Sid;
        DWORD Attributes;
    } SID_AND_ATTRIBUTES;

    typedef struct _PROCESS_BASIC_INFORMATION {
        NTSTATUS ExitStatus;
        PVOID PebBaseAddress;
        ULONG_PTR AffinityMask;
        LONG BasePriority;
        ULONG_PTR UniqueProcessId;
        ULONG_PTR InheritedFromUniqueProcessId;
    } PROCESS_BASIC_INFORMATION;

    typedef struct _TOKEN_MANDATORY_LABEL {
        SID_AND_ATTRIBUTES Label;
    } TOKEN_MANDATORY_LABEL, *PTOKEN_MANDATORY_LABEL;

    typedef struct _PROCESS_EXTENDED_BASIC_INFORMATION {
        SIZE_T Size;
        PROCESS_BASIC_INFORMATION BasicInfo;
        union {
            ULONG Flags;
            struct {
                ULONG IsProtectedProcess : 1;
                ULONG IsWow64Process : 1;
                ULONG IsProcessDeleting : 1;
                ULONG IsCrossSessionCreate : 1;
                ULONG IsFrozen : 1;
                ULONG IsBackground : 1;
                ULONG IsStronglyNamed : 1;
                ULONG IsSecureProcess : 1;
                ULONG IsSubsystemProcess : 1;
                ULONG SpareBits : 23;
            };
        };
    } PROCESS_EXTENDED_BASIC_INFORMATION;

    typedef struct _PROCESS_MEMORY_COUNTERS {
        DWORD cb;
        DWORD PageFaultCount;
        SIZE_T PeakWorkingSetSize;
        SIZE_T WorkingSetSize;
        SIZE_T QuotaPeakPagedPoolUsage;
        SIZE_T QuotaPagedPoolUsage;
        SIZE_T QuotaPeakNonPagedPoolUsage;
        SIZE_T QuotaNonPagedPoolUsage;
        SIZE_T PagefileUsage;
        SIZE_T PeakPagefileUsage;
    } PROCESS_MEMORY_COUNTERS;

    // Token information classes
    typedef enum _TOKEN_INFORMATION_CLASS {
        TokenUser = 1,
        TokenGroups,
        TokenPrivileges,
        TokenOwner,
        TokenPrimaryGroup,
        TokenDefaultDacl,
        TokenSource,
        TokenType,
        TokenImpersonationLevel,
        TokenStatistics,
        TokenRestrictedSids,
        TokenSessionId,
        TokenGroupsAndPrivileges,
        TokenSessionReference,
        TokenSandBoxInert,
        TokenAuditPolicy,
        TokenOrigin,
        TokenElevationType,
        TokenLinkedToken,
        TokenElevation,
        TokenHasRestrictions,
        TokenAccessInformation,
        TokenVirtualizationAllowed,
        TokenVirtualizationEnabled,
        TokenIntegrityLevel,
        TokenUIAccess,
        TokenMandatoryPolicy,
        TokenLogonSid,
        MaxTokenInfoClass
    } TOKEN_INFORMATION_CLASS;

    // Process information classes
    typedef enum _PROCESSINFOCLASS {
        ProcessBasicInformation = 0,
        ProcessQuotaLimits,
        ProcessIoCounters,
        ProcessVmCounters,
        ProcessTimes,
        ProcessBasePriority,
        ProcessRaisePriority,
        ProcessDebugPort,
        ProcessExceptionPort,
        ProcessAccessToken,
        ProcessLdtInformation,
        ProcessLdtSize,
        ProcessDefaultHardErrorMode,
        ProcessIoPortHandlers,
        ProcessPooledUsageAndLimits,
        ProcessWorkingSetWatch,
        ProcessUserModeIOPL,
        ProcessEnableAlignmentFaultFixup,
        ProcessPriorityClass,
        ProcessWx86Information,
        ProcessHandleCount,
        ProcessAffinityMask,
        ProcessPriorityBoost,
        ProcessDeviceMap,
        ProcessSessionInformation,
        ProcessForegroundInformation,
        ProcessWow64Information,
        ProcessImageFileName,
        ProcessLUIDDeviceMapsEnabled,
        ProcessBreakOnTermination,
        ProcessDebugObjectHandle,
        ProcessDebugFlags,
        ProcessHandleTracing,
        MaxProcessInfoClass
    } PROCESSINFOCLASS;

    // Additional types
    typedef void* PSID;
    typedef BYTE* PBOOL;
    typedef TOKEN_PRIVILEGES* PTOKEN_PRIVILEGES;
    typedef PRIVILEGE_SET* PPRIVILEGE_SET;
    typedef LUID* PLUID;
    typedef BOOL* LPBOOL;
    typedef HMODULE* LPHMODULE;
    typedef HANDLE* PHANDLE;
    typedef TOKEN_INFORMATION_CLASS* PTOKEN_INFORMATION_CLASS;
    typedef DWORD* PDWORD;
    typedef unsigned char UCHAR;
    typedef UCHAR* PUCHAR;
    typedef SID_IDENTIFIER_AUTHORITY* PSID_IDENTIFIER_AUTHORITY;

    // Forward declarations for structures
    struct _PROCESS_BASIC_INFORMATION;
    typedef struct _PROCESS_BASIC_INFORMATION PROCESS_BASIC_INFORMATION;
    
    typedef struct _SID_AND_ATTRIBUTES {
        PSID Sid;
        DWORD Attributes;
    } SID_AND_ATTRIBUTES;

    typedef struct _PROCESS_BASIC_INFORMATION {
        NTSTATUS ExitStatus;
        PVOID PebBaseAddress;
        ULONG_PTR AffinityMask;
        LONG BasePriority;
        ULONG_PTR UniqueProcessId;
        ULONG_PTR InheritedFromUniqueProcessId;
    } PROCESS_BASIC_INFORMATION;

    #define SECURITY_NT_AUTHORITY {0,0,0,0,0,5}

    // Mock function declarations
    inline HANDLE CreateToolhelp32Snapshot(DWORD dwFlags, DWORD th32ProcessID) {
        printf("[MOCK] CreateToolhelp32Snapshot called\n");
        return (HANDLE)0x12345678;
    }

    inline BOOL Process32First(HANDLE hSnapshot, PROCESSENTRY32* lppe) {
        printf("[MOCK] Process32First called\n");
        if (lppe) {
            strcpy(lppe->szExeFile, "notepad.exe");
            lppe->th32ProcessID = 1234;
        }
        return TRUE;
    }

    inline BOOL Process32Next(HANDLE hSnapshot, PROCESSENTRY32* lppe) {
        printf("[MOCK] Process32Next called\n");
        static int count = 0;
        count++;
        if (count > 3) return FALSE;
        
        if (lppe) {
            sprintf(lppe->szExeFile, "process%d.exe", count);
            lppe->th32ProcessID = 1234 + count;
        }
        return TRUE;
    }

    inline BOOL Thread32First(HANDLE hSnapshot, THREADENTRY32* lpte) {
        printf("[MOCK] Thread32First called\n");
        if (lpte) {
            lpte->th32ThreadID = 5678;
            lpte->th32OwnerProcessID = 1234;
        }
        return TRUE;
    }

    inline BOOL Thread32Next(HANDLE hSnapshot, THREADENTRY32* lpte) {
        printf("[MOCK] Thread32Next called\n");
        static int count = 0;
        count++;
        return (count < 3) ? TRUE : FALSE;
    }

    inline BOOL IsWow64Process(HANDLE hProcess, PBOOL Wow64Process) {
        printf("[MOCK] IsWow64Process called\n");
        if (Wow64Process) *Wow64Process = FALSE;
        return TRUE;
    }

    inline BOOL EnumProcessModules(HANDLE hProcess, HMODULE* lphModule, DWORD cb, LPDWORD lpcbNeeded) {
        printf("[MOCK] EnumProcessModules called\n");
        if (lpcbNeeded) *lpcbNeeded = sizeof(HMODULE) * 5;
        return TRUE;
    }

    inline BOOL OpenProcessToken(HANDLE ProcessHandle, DWORD DesiredAccess, PHANDLE TokenHandle) {
        printf("[MOCK] OpenProcessToken called\n");
        if (TokenHandle) *TokenHandle = (HANDLE)0x87654321;
        return TRUE;
    }

    inline BOOL GetTokenInformation(HANDLE TokenHandle, TOKEN_INFORMATION_CLASS TokenInformationClass, 
                                   LPVOID TokenInformation, DWORD TokenInformationLength, PDWORD ReturnLength) {
        printf("[MOCK] GetTokenInformation called\n");
        if (ReturnLength) *ReturnLength = 16;
        if (TokenInformation && TokenInformationClass == TokenElevation) {
            TOKEN_ELEVATION* elevation = (TOKEN_ELEVATION*)TokenInformation;
            elevation->TokenIsElevated = 1;
        }
        return TRUE;
    }

    inline PUCHAR GetSidSubAuthorityCount(PSID pSid) {
        printf("[MOCK] GetSidSubAuthorityCount called\n");
        static UCHAR count = 2;
        return &count;
    }

    inline PDWORD GetSidSubAuthority(PSID pSid, DWORD nSubAuthority) {
        printf("[MOCK] GetSidSubAuthority called\n");
        static DWORD authority = SECURITY_MANDATORY_HIGH_RID;
        return &authority;
    }

    inline BOOL GetProcessMemoryInfo(HANDLE Process, PROCESS_MEMORY_COUNTERS* ppsmemCounters, DWORD cb) {
        printf("[MOCK] GetProcessMemoryInfo called\n");
        if (ppsmemCounters) {
            ppsmemCounters->WorkingSetSize = 1024 * 1024 * 50; // 50MB
        }
        return TRUE;
    }

    inline BOOL LookupPrivilegeValueA(LPCSTR lpSystemName, LPCSTR lpName, PLUID lpLuid) {
        printf("[MOCK] LookupPrivilegeValueA called for: %s\n", lpName ? lpName : "NULL");
        if (lpLuid) {
            lpLuid->LowPart = 0x12345678;
            lpLuid->HighPart = 0;
        }
        return TRUE;
    }

    inline BOOL PrivilegeCheck(HANDLE ClientToken, PPRIVILEGE_SET RequiredPrivileges, LPBOOL pfResult) {
        printf("[MOCK] PrivilegeCheck called\n");
        if (pfResult) *pfResult = TRUE;
        return TRUE;
    }

    inline BOOL AdjustTokenPrivileges(HANDLE TokenHandle, BOOL DisableAllPrivileges, PTOKEN_PRIVILEGES NewState,
                                     DWORD BufferLength, PTOKEN_PRIVILEGES PreviousState, PDWORD ReturnLength) {
        printf("[MOCK] AdjustTokenPrivileges called\n");
        return TRUE;
    }

    inline BOOL AllocateAndInitializeSid(
        PSID_IDENTIFIER_AUTHORITY pIdentifierAuthority, BYTE nSubAuthorityCount,
        DWORD nSubAuthority0, DWORD nSubAuthority1, DWORD nSubAuthority2,
        DWORD nSubAuthority3, DWORD nSubAuthority4, DWORD nSubAuthority5,
        DWORD nSubAuthority6, DWORD nSubAuthority7, PSID* pSid) {
        printf("[MOCK] AllocateAndInitializeSid called\n");
        if (pSid) *pSid = (PSID)malloc(32); // Mock SID
        return TRUE;
    }

    inline BOOL CheckTokenMembership(HANDLE TokenHandle, PSID SidToCheck, PBOOL IsMember) {
        printf("[MOCK] CheckTokenMembership called\n");
        if (IsMember) *IsMember = TRUE;
        return TRUE;
    }

    inline PVOID FreeSid(PSID pSid) {
        printf("[MOCK] FreeSid called\n");
        if (pSid) free(pSid);
        return NULL;
    }

    inline BOOL GetUserNameA(LPSTR lpBuffer, LPDWORD pcbBuffer) {
        printf("[MOCK] GetUserNameA called\n");
        if (lpBuffer && pcbBuffer && *pcbBuffer >= 8) {
            strcpy(lpBuffer, "mockuser");
            *pcbBuffer = 8;
            return TRUE;
        }
        return FALSE;
    }

    inline int WideCharToMultiByte(UINT CodePage, DWORD dwFlags, LPCWSTR lpWideCharStr, int cchWideChar,
                                  LPSTR lpMultiByteStr, int cbMultiByte, LPCSTR lpDefaultChar, LPBOOL lpUsedDefaultChar) {
        printf("[MOCK] WideCharToMultiByte called\n");
        if (!lpMultiByteStr) return 100; // Size needed
        if (cbMultiByte > 0) {
            strcpy(lpMultiByteStr, "converted");
            return 9;
        }
        return 0;
    }

    inline int MultiByteToWideChar(UINT CodePage, DWORD dwFlags, LPCSTR lpMultiByteStr, int cbMultiByte,
                                  LPWSTR lpWideCharStr, int cchWideChar) {
        printf("[MOCK] MultiByteToWideChar called\n");
        if (!lpWideCharStr) return 100; // Size needed
        if (cchWideChar > 0) {
            wcscpy(lpWideCharStr, L"converted");
            return 9;
        }
        return 0;
    }

    inline DWORD WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds) {
        printf("[MOCK] WaitForSingleObject called\n");
        return 0; // WAIT_OBJECT_0
    }

    inline DWORD GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh) {
        printf("[MOCK] GetFileSize called\n");
        if (lpFileSizeHigh) *lpFileSizeHigh = 0;
        return 1024; // Mock file size
    }

    inline HANDLE CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
                             void* lpSecurityAttributes, DWORD dwCreationDisposition,
                             DWORD dwFlagsAndAttributes, HANDLE hTemplateFile) {
        printf("[MOCK] CreateFileA called for: %s\n", lpFileName);
        return (HANDLE)0x98765432;
    }

    inline BOOL ReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead,
                        LPDWORD lpNumberOfBytesRead, void* lpOverlapped) {
        printf("[MOCK] ReadFile called\n");
        if (lpNumberOfBytesRead) *lpNumberOfBytesRead = nNumberOfBytesToRead;
        return TRUE;
    }

    inline BOOL GetExitCodeProcess(HANDLE hProcess, LPDWORD lpExitCode) {
        printf("[MOCK] GetExitCodeProcess called\n");
        if (lpExitCode) *lpExitCode = STILL_ACTIVE;
        return TRUE;
    }
    
    #define __cpuid(info, leaf) memset(info, 0, sizeof(int) * 4)
    #define __nop() 
    
    // NT status codes
    #define NT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)
    
    // Additional mocks will be added as needed during development
    
#endif // _WIN32

#endif // CROSS_PLATFORM_H
