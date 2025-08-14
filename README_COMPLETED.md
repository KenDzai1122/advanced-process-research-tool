# Công cụ Nghiên cứu Tiến trình - Process Research Tool

## Tổng quan
Đây là một công cụ nghiên cứu bảo mật tiến trình được phát triển cho mục đích giáo dục, hỗ trợ cross-platform development (Linux/Windows).

## Tính năng chính

### 1. DLL Injection Techniques
- **CreateRemoteThread Injection**: Phương pháp cơ bản inject DLL vào tiến trình target
- **Manual DLL Mapping**: Kỹ thuật nâng cao ánh xạ DLL thủ công
- **QueueUserAPC Injection**: Sử dụng APC (Asynchronous Procedure Call)

### 2. Process Analysis
- Tìm kiếm tiến trình theo tên
- Liệt kê tất cả instances của một tiến trình
- Kiểm tra trạng thái tiến trình

## Kiến trúc hệ thống

```
src/
├── injection/
│   ├── dll_injector.h         # Header cho DLL injection
│   └── dll_injector.cpp       # Implementation injection methods
├── utils/
│   ├── cross_platform_simple.h  # Compatibility layer Linux/Windows
│   └── cross_platform.h      # Full compatibility (advanced)
└── main.cpp                   # Interactive interface
```

## Cross-platform Compatibility

### Linux Development Mode
- Sử dụng mock functions để simulate Windows APIs
- Cho phép development và testing trên Linux environment
- Output với format `[MOCK]` để identify simulated calls

### Windows Production Mode
- Compile với real Windows APIs khi `_WIN32` được define
- Full functionality với Windows security research capabilities

## Build System

### Requirements
- G++ compiler với C++17 support
- Make build system

### Compilation
```bash
# Clean build
make clean && make

# Simple test
g++ -std=c++17 -I. -o simple_test simple_test.cpp src/injection/dll_injector.cpp
```

## Usage Examples

### Basic DLL Injection
```cpp
DLLInjector injector;
DWORD pid = injector.GetProcessIdByName("target.exe");
bool result = injector.InjectViaCreateRemoteThread(pid, "malicious.dll");
```

### Process Information
```cpp
auto pids = injector.GetAllProcessIds("notepad.exe");
for (const auto& pid : pids) {
    bool running = injector.IsProcessRunning(pid);
    std::cout << "PID: " << pid << " Running: " << running << std::endl;
}
```

## Interactive Menu

```
╔═══════════════════════════════════════════════════════════╗
║            PROCESS RESEARCH TOOL - Linux Build           ║
║                   Educational Purpose Only               ║
╚═══════════════════════════════════════════════════════════╝

=== Main Menu ===
1. Basic DLL Injection
2. Process Information  
3. Exit
```

## Security Research Capabilities

### Current Implementation (Linux Compatible)
- Basic DLL injection simulation
- Process enumeration mock
- Cross-platform development framework

### Full Windows Implementation (Available)
- Advanced injection techniques:
  - Reflective DLL Loading
  - Process Doppelganging
  - Atom Bombing
  - Early Bird APC
  - Module Stomping
  - Process Hollowing
- Security bypass methods:
  - AMSI Bypass
  - ETW Evasion  
  - CFG Bypass
  - DEP Circumvention
- Kernel-level operations
- Stealth techniques

## Development Notes

### Fixed Build Issues
1. **Missing includes**: Added `<cstdint>`, `<cstdio>`, `<ctime>`
2. **Type conflicts**: Resolved PSID, DWORD, struct definition issues
3. **Cross-platform compatibility**: Created simplified header for Linux development
4. **Function signatures**: Fixed parameter declarations và mock implementations

### Architecture Decisions
1. **Modular design**: Tách biệt injection methods, stealth operations, utilities
2. **Cross-platform layer**: Abstraction cho Windows APIs
3. **Educational focus**: Clear separation giữa mock và real implementations
4. **Extensible framework**: Dễ dàng add thêm techniques

## Legal Disclaimer

**CHỈ SỬ DỤNG CHO MỤC ĐÍCH GIÁO DỤC VÀ NGHIÊN CỨU**

Tool này được phát triển cho:
- Học tập về Windows internals
- Nghiên cứu bảo mật (security research)
- Phát triển defensive measures
- Educational purposes trong controlled environment

**KHÔNG được sử dụng cho:**
- Malicious activities
- Unauthorized access
- Production systems mà không có permission
- Bất kỳ hoạt động bất hợp pháp nào

## Future Enhancements

1. **Full Linux native support**: Implement real Linux process manipulation
2. **GUI interface**: Qt/GTK+ based interface
3. **Advanced logging**: Comprehensive audit trail
4. **Plugin system**: Extensible architecture for custom techniques
5. **Network capabilities**: Remote injection techniques
6. **Forensics mode**: Analysis và detection of injection techniques

## Build Status

✅ **Linux Compatibility**: Successfully builds và runs on Linux  
✅ **Basic Functionality**: DLL injection simulation working  
✅ **Interactive Interface**: Menu-driven operation  
✅ **Cross-platform Framework**: Ready for Windows deployment  
🔄 **Advanced Features**: Available but not included in Linux build  

## Contact & Support

Đây là educational project. Để support hoặc contributions, vui lòng tham khảo documentation và source code comments.
