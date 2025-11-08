# Quick Commands for Your Setup

## ✅ You're in UCRT64 - Perfect for Modern Windows!

---

## 🚀 Run These Commands Now

```bash
# 1. Install dependencies (one-time setup)
pacman -S mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-wxWidgets make

# 2. Make scripts executable
chmod +x build-ucrt64.sh build-msys2-universal.sh

# 3. Build with the UCRT64 script
./build-ucrt64.sh

# OR build with make directly
make

# 4. Run your app
./TodoApp.exe
```

---

## 📋 Copy-Paste Solution

Just copy and paste this entire block:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-wxWidgets make && chmod +x *.sh && make && ./TodoApp.exe
```

This will:
1. ✅ Install all dependencies
2. ✅ Make scripts executable  
3. ✅ Build the app
4. ✅ Run it

---

## 🔧 Alternative: Use Universal Script

The universal script works in ANY MSYS2 environment:

```bash
./build-msys2-universal.sh
```

It auto-detects UCRT64 and uses the right packages!

---

## 📂 What Files to Use

| File | Purpose | Use This? |
|------|---------|-----------|
| `build-ucrt64.sh` | UCRT64 specific | ✅ YES |
| `build-msys2-universal.sh` | Works everywhere | ✅ YES |
| `build-msys2.sh` | MINGW64 only | ❌ NO (wrong env) |
| `Makefile` | Direct make | ✅ YES |

---

## ⚡ Fastest Way to Build

```bash
make
```

That's it! The Makefile works with wx-config which auto-detects your environment.

---

## 🎯 What You Need

From your error, you need to install wxWidgets for UCRT64:

```bash
# This is the exact package you're missing:
pacman -S mingw-w64-ucrt-x86_64-wxWidgets

# This installs the compiler (if not already installed):
pacman -S mingw-w64-ucrt-x86_64-toolchain
```

---

## ✅ Verify Installation

```bash
# Check if installed correctly:
g++ --version
wx-config --version
make --version

# All three should return version numbers
```

---

## 🎉 After Building

Your `TodoApp.exe` will be in the same directory. Run it with:

```bash
./TodoApp.exe
```

Or just double-click it in File Explorer!

---

**Need help? See UCRT64_SETUP.md for full guide!**