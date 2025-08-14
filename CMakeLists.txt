cmake_minimum_required(VERSION 3.16)
project(ProcessResearchTool)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set build type if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler-specific options
if(MSVC)
    add_compile_options(/W4)
    add_definitions(-DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(WIN32)
        add_definitions(-DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN)
    endif()
endif()

# Include directories
include_directories(src)

# Source files for main executable
set(MAIN_SOURCES
    src/main.cpp
    src/injection/dll_injector.cpp
    src/injection/advanced_injection.cpp
    src/stealth/process_stealth.cpp
    src/stealth/advanced_bypass.cpp
    src/stealth/kernel_operations.cpp
    src/utils/process_utils.cpp
)

# Source files for example DLL
set(DLL_SOURCES
    examples/example_dll.cpp
)

# Main executable
add_executable(process_research_tool ${MAIN_SOURCES})

# Example DLL
add_library(example_dll SHARED ${DLL_SOURCES})

# Windows-specific libraries
if(WIN32)
    target_link_libraries(process_research_tool
        psapi
        ntdll
        advapi32
        kernel32
        user32
    )
    
    target_link_libraries(example_dll
        kernel32
        user32
    )
    
    # Set output directory
    set_target_properties(process_research_tool PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
    
    set_target_properties(example_dll PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    )
endif()

# Debug configuration
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_definitions(-DDEBUG)
    if(MSVC)
        add_compile_options(/Zi)
    else()
        add_compile_options(-g)
    endif()
endif()

# Release configuration
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_definitions(-DNDEBUG)
    if(MSVC)
        add_compile_options(/O2)
    else()
        add_compile_options(-O3)
    endif()
endif()

# Install targets
install(TARGETS process_research_tool
    RUNTIME DESTINATION bin
)

install(TARGETS example_dll
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
)

# Documentation
install(FILES README.md DESTINATION .)

# Create build info
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/build_info.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/build_info.h"
)

include_directories("${CMAKE_CURRENT_BINARY_DIR}")

# Custom targets
add_custom_target(docs
    COMMAND echo "Building documentation..."
    COMMENT "Generate documentation"
)

# Package configuration
set(CPACK_PACKAGE_NAME "ProcessResearchTool")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Educational tool for process manipulation research")
set(CPACK_PACKAGE_VENDOR "Security Research")

include(CPack)
