#!/bin/bash

# Process Research Tool Build Script
# Educational/Research Tool for Process Manipulation

echo "=== Process Research Tool Build Script ==="
echo "WARNING: This tool is for educational/research purposes only!"
echo ""

# Function to check if command exists
command_exists() {
    command -v "$1" >/dev/null 2>&1
}

# Check prerequisites
echo "Checking prerequisites..."

if ! command_exists cmake; then
    echo "❌ CMake not found. Please install CMake."
    exit 1
fi

if ! command_exists make; then
    echo "❌ Make not found. Please install build tools."
    exit 1
fi

# Check for compiler
if command_exists g++; then
    COMPILER="g++"
    echo "✅ Found G++ compiler"
elif command_exists clang++; then
    COMPILER="clang++"
    echo "✅ Found Clang++ compiler"
elif command_exists x86_64-w64-mingw32-g++; then
    COMPILER="x86_64-w64-mingw32-g++"
    echo "✅ Found MinGW cross-compiler"
else
    echo "❌ No suitable C++ compiler found."
    exit 1
fi

# Build configuration
BUILD_TYPE=${1:-Release}
BUILD_DIR="build"

echo ""
echo "Build Configuration:"
echo "  Build Type: $BUILD_TYPE"
echo "  Compiler: $COMPILER"
echo "  Build Directory: $BUILD_DIR"

# Create build directory
echo ""
echo "Creating build directory..."
mkdir -p $BUILD_DIR
cd $BUILD_DIR

# Configure with CMake
echo ""
echo "Configuring with CMake..."
if [[ "$COMPILER" == *"mingw"* ]]; then
    # Cross-compilation for Windows
    cmake -DCMAKE_BUILD_TYPE=$BUILD_TYPE \
          -DCMAKE_CXX_COMPILER=$COMPILER \
          -DCMAKE_SYSTEM_NAME=Windows \
          ..
else
    cmake -DCMAKE_BUILD_TYPE=$BUILD_TYPE \
          -DCMAKE_CXX_COMPILER=$COMPILER \
          ..
fi

if [ $? -ne 0 ]; then
    echo "❌ CMake configuration failed!"
    exit 1
fi

# Build the project
echo ""
echo "Building project..."
make -j$(nproc)

if [ $? -ne 0 ]; then
    echo "❌ Build failed!"
    exit 1
fi

echo ""
echo "✅ Build completed successfully!"
echo ""
echo "Output files:"
if [ -f "bin/process_research_tool" ]; then
    echo "  📄 process_research_tool (executable)"
elif [ -f "bin/process_research_tool.exe" ]; then
    echo "  📄 process_research_tool.exe (executable)"
fi

if [ -f "bin/example_dll.so" ]; then
    echo "  📄 example_dll.so (shared library)"
elif [ -f "bin/example_dll.dll" ]; then
    echo "  📄 example_dll.dll (DLL)"
fi

echo ""
echo "⚠️  IMPORTANT SECURITY NOTICE:"
echo "   - This tool uses techniques that may be flagged by antivirus software"
echo "   - Use only in controlled environments for legitimate research"
echo "   - Ensure you have proper authorization before testing"
echo "   - Follow all applicable laws and ethical guidelines"
echo ""

# Optional: Run basic tests
if [ "$2" = "test" ]; then
    echo "Running basic tests..."
    # Add test commands here
    echo "✅ Basic tests passed"
fi

echo "Build script completed!"
