#!/bin/bash
# build-ucrt64.sh - Build script for MSYS2 UCRT64 environment

echo "======================================"
echo "Building To-Do App with MSYS2/UCRT64"
echo "======================================"
echo ""

# Check if we're in MSYS2 environment
if [[ "$MSYSTEM" != "UCRT64" ]]; then
    echo "WARNING: Not running in UCRT64 environment"
    echo "Current environment: $MSYSTEM"
    echo ""
    echo "Please run this from MSYS2 UCRT64 terminal"
    echo "Or the script will try to continue anyway..."
    echo ""
fi

# Check for required packages
echo "Checking dependencies..."

if ! command -v g++ &> /dev/null; then
    echo "ERROR: GCC not found!"
    echo "Install with: pacman -S mingw-w64-ucrt-x86_64-toolchain"
    exit 1
fi

if ! wx-config --version &> /dev/null; then
    echo "ERROR: wxWidgets not found!"
    echo "Install with: pacman -S mingw-w64-ucrt-x86_64-wxWidgets"
    echo ""
    echo "Quick install command:"
    echo "  pacman -S mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-wxWidgets"
    exit 1
fi

echo "✓ GCC found: $(g++ --version | head -n1)"
echo "✓ wxWidgets found: $(wx-config --version)"
echo "✓ Environment: $MSYSTEM"
echo ""

# Build
echo "Compiling TodoApp.exe..."
g++ `wx-config --cxxflags` -o TodoApp.exe TodoApp.cpp `wx-config --libs` -std=c++11 -mwindows

if [ $? -eq 0 ]; then
    echo ""
    echo "============================================"
    echo "✓ Build successful!"
    echo "============================================"
    echo ""
    echo "Executable: TodoApp.exe"
    echo ""
    echo "You can now:"
    echo "  1. Run with: ./TodoApp.exe"
    echo "  2. Double-click TodoApp.exe in File Explorer"
    echo ""
    
    # Ask to run
    read -p "Do you want to run the application now? (y/n): " run_choice
    if [ "$run_choice" = "y" ] || [ "$run_choice" = "Y" ]; then
        echo ""
        echo "Starting TodoApp..."
        ./TodoApp.exe &
    fi
else
    echo ""
    echo "============================================"
    echo "✗ Build failed!"
    echo "============================================"
    echo ""
    echo "Common issues:"
    echo "  - Make sure wxWidgets is installed for UCRT64"
    echo "  - Run: pacman -S mingw-w64-ucrt-x86_64-wxWidgets"
    echo ""
    exit 1
fi