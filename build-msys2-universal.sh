#!/bin/bash
# build-msys2-universal.sh - Universal build script for MSYS2
# Works with MINGW64, MINGW32, UCRT64, CLANG64

echo "=========================================="
echo "Building To-Do App with MSYS2"
echo "=========================================="
echo ""

# Detect MSYS2 environment
if [ -z "$MSYSTEM" ]; then
    echo "ERROR: Not running in MSYS2 environment!"
    echo "Please open one of these terminals:"
    echo "  - MSYS2 MINGW64"
    echo "  - MSYS2 UCRT64 (recommended for modern Windows)"
    echo "  - MSYS2 CLANG64"
    exit 1
fi

echo "Detected environment: $MSYSTEM"
echo ""

# Determine package prefix based on environment
case "$MSYSTEM" in
    MINGW64)
        PKG_PREFIX="mingw-w64-x86_64"
        ;;
    MINGW32)
        PKG_PREFIX="mingw-w64-i686"
        ;;
    UCRT64)
        PKG_PREFIX="mingw-w64-ucrt-x86_64"
        ;;
    CLANG64)
        PKG_PREFIX="mingw-w64-clang-x86_64"
        ;;
    *)
        echo "ERROR: Unknown MSYS2 environment: $MSYSTEM"
        exit 1
        ;;
esac

echo "Using package prefix: $PKG_PREFIX"
echo ""

# Check for required packages
echo "Checking dependencies..."

if ! command -v g++ &> /dev/null && ! command -v clang++ &> /dev/null; then
    echo "ERROR: Compiler not found!"
    echo "Install with: pacman -S ${PKG_PREFIX}-toolchain"
    exit 1
fi

if ! wx-config --version &> /dev/null 2>&1; then
    echo "ERROR: wxWidgets not found!"
    echo ""
    echo "Install with this command:"
    echo "  pacman -S ${PKG_PREFIX}-wxWidgets"
    echo ""
    echo "Or install both toolchain and wxWidgets:"
    echo "  pacman -S ${PKG_PREFIX}-toolchain ${PKG_PREFIX}-wxWidgets"
    echo ""
    exit 1
fi

# Show versions
if command -v g++ &> /dev/null; then
    echo "✓ GCC found: $(g++ --version | head -n1)"
    COMPILER="g++"
elif command -v clang++ &> /dev/null; then
    echo "✓ Clang found: $(clang++ --version | head -n1)"
    COMPILER="clang++"
fi

echo "✓ wxWidgets found: $(wx-config --version)"
echo ""

# Build
echo "Compiling TodoApp.exe with $COMPILER..."
echo ""

$COMPILER `wx-config --cxxflags` -o TodoApp.exe TodoApp.cpp `wx-config --libs` -std=c++11 -mwindows

if [ $? -eq 0 ]; then
    echo ""
    echo "============================================"
    echo "✓ BUILD SUCCESSFUL!"
    echo "============================================"
    echo ""
    echo "Output file: TodoApp.exe"
    echo "Environment: $MSYSTEM"
    echo "Compiler: $COMPILER"
    echo ""
    echo "You can now:"
    echo "  1. Run from terminal: ./TodoApp.exe"
    echo "  2. Double-click TodoApp.exe in File Explorer"
    echo ""
    
    # Check dependencies
    echo "Checking dependencies..."
    if command -v ldd &> /dev/null; then
        echo ""
        ldd TodoApp.exe | grep -E "msys|mingw|ucrt" | head -n 5
        echo "  ..."
    fi
    echo ""
    
    # Ask to run
    read -p "Run the application now? (y/n): " run_choice
    if [ "$run_choice" = "y" ] || [ "$run_choice" = "Y" ]; then
        echo ""
        echo "Starting TodoApp..."
        ./TodoApp.exe &
        echo "Application started in background!"
    fi
else
    echo ""
    echo "============================================"
    echo "✗ BUILD FAILED!"
    echo "============================================"
    echo ""
    echo "Troubleshooting:"
    echo "  1. Make sure all dependencies are installed:"
    echo "     pacman -S ${PKG_PREFIX}-toolchain ${PKG_PREFIX}-wxWidgets"
    echo ""
    echo "  2. Update your MSYS2 packages:"
    echo "     pacman -Syu"
    echo ""
    echo "  3. Check that TodoApp.cpp exists in current directory"
    echo ""
    exit 1
fi