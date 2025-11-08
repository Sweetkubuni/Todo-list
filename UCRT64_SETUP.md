# UCRT64 Setup Guide - To-Do App

Quick setup guide for building the To-Do app with MSYS2 UCRT64 environment.

## Why UCRT64?

**UCRT64 is recommended for modern Windows!**

- Uses Universal C Runtime (Windows 10+)
- Better compatibility with modern Windows APIs
- Newer toolchain and libraries
- Same performance as MINGW64

---

## 🚀 Quick Setup (5 Minutes)

### Step 1: Open UCRT64 Terminal

1. **Start Menu** → Search "**MSYS2 UCRT64**"
2. Click to open the terminal

### Step 2: Install Dependencies

```bash
# Update package database (first time only)
pacman -Syu

# Install compiler and wxWidgets
pacman -S mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-wxWidgets make
```

When prompted, press `Enter` to install all packages.

### Step 3: Build the App

```bash
# Navigate to your project
cd /d/c++/To-Do

# Make script executable
chmod +x build-ucrt64.sh

# Build
./build-ucrt64.sh

# Or use make directly
make
```

### Step 4: Run

```bash
./TodoApp.exe
```

**Done! 🎉**

---

## 📋 One-Command Setup

If you're in a hurry, run this single command block:

```bash
# Install everything and build
pacman -S --needed mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-wxWidgets make && \
cd /d/c++/To-Do && \
make && \
./TodoApp.exe
```

---

## 🔧 Manual Compilation

If you want to compile without scripts:

```bash
g++ `wx-config --cxxflags` -o TodoApp.exe TodoApp.cpp `wx-config --libs` -std=c++11 -mwindows
```

---

## 🛠️ Installed Packages

After setup, you'll have:

| Package | Purpose |
|---------|---------|
| `mingw-w64-ucrt-x86_64-gcc` | C++ compiler |
| `mingw-w64-ucrt-x86_64-binutils` | Build tools |
| `mingw-w64-ucrt-x86_64-wxWidgets` | GUI library |
| `make` | Build automation |

Total install size: ~500 MB

---

## ⚠️ Troubleshooting

### "g++ not recognized"

Make sure you're in the **UCRT64** terminal (not MSYS, MINGW64, etc.)

Check your terminal title bar - it should say "MSYS2 UCRT64"

### "wx-config not found"

```bash
# Install wxWidgets
pacman -S mingw-w64-ucrt-x86_64-wxWidgets

# Verify installation
wx-config --version
```

### "pacman command not found"

You're not in an MSYS2 terminal. Open **MSYS2 UCRT64** from the Start Menu.

### Build errors

```bash
# Update all packages
pacman -Syu

# Clean and rebuild
make clean
make
```

### DLL errors when running

The app needs DLLs from MSYS2. Two solutions:

**Option 1: Run from MSYS2 terminal**
```bash
./TodoApp.exe
```

**Option 2: Copy DLLs to app directory**
```bash
# Find required DLLs
ldd TodoApp.exe

# Copy them (example)
cp /ucrt64/bin/libgcc_s_seh-1.dll .
cp /ucrt64/bin/libstdc++-6.dll .
cp /ucrt64/bin/libwinpthread-1.dll .
# ... and wxWidgets DLLs
```

**Option 3: Static linking (larger executable)**

Edit the Makefile and add:
```makefile
LDFLAGS = `wx-config --libs` -static-libgcc -static-libstdc++
```

---

## 🆚 UCRT64 vs MINGW64

| Feature | UCRT64 | MINGW64 |
|---------|--------|---------|
| Runtime | Universal CRT (ucrt) | msvcrt.dll |
| Windows | 10+ | 7+ |
| Modern APIs | Better support | Limited |
| Performance | Same | Same |
| Recommended | ✅ Yes | For older Windows |

**Use UCRT64 unless you need Windows 7 support.**

---

## 📝 Available Build Scripts

You have three scripts to choose from:

| Script | Description |
|--------|-------------|
| `build-ucrt64.sh` | Optimized for UCRT64 |
| `build-msys2-universal.sh` | Works with any MSYS2 environment |
| `build.sh` | Original (MINGW64 focused) |

All produce the same result! Use whichever you prefer.

---

## 💡 Pro Tips

1. **Add MSYS2 to PATH (optional)**
   
   Add to Windows PATH: `C:\msys64\ucrt64\bin`
   
   Then you can use MSYS2 tools from any terminal!

2. **Quick rebuild**
   ```bash
   make clean && make
   ```

3. **See all compiler flags**
   ```bash
   wx-config --cxxflags
   wx-config --libs
   ```

4. **Check what DLLs your app needs**
   ```bash
   ldd TodoApp.exe
   ```

5. **Install additional libraries**
   ```bash
   # Search for packages
   pacman -Ss packagename
   
   # Install
   pacman -S mingw-w64-ucrt-x86_64-packagename
   ```

---

## 🔄 Switching Between Environments

You can have multiple MSYS2 environments installed:

```bash
# In UCRT64 terminal
pacman -S mingw-w64-ucrt-x86_64-wxWidgets

# In MINGW64 terminal  
pacman -S mingw-w64-x86_64-wxWidgets

# In CLANG64 terminal
pacman -S mingw-w64-clang-x86_64-wxWidgets
```

Each environment is independent. Your app will work the same in all!

---

## ✅ Verification

After building, verify everything works:

```bash
# File should exist
ls -lh TodoApp.exe

# Should be ~2-3 MB
# file TodoApp.exe
file TodoApp.exe

# Run it
./TodoApp.exe
```

You should see the To-Do List window! 🎉

---

## 📚 Next Steps

- Add features to TodoApp.cpp
- Try building other wxWidgets examples
- Explore MSYS2 package repository
- Read the main README.md for app features

---

## 🆘 Still Having Issues?

1. Make sure you're in **MSYS2 UCRT64** terminal (check title bar)
2. Run `pacman -Syu` to update everything
3. Delete and reinstall wxWidgets:
   ```bash
   pacman -R mingw-w64-ucrt-x86_64-wxWidgets
   pacman -S mingw-w64-ucrt-x86_64-wxWidgets
   ```
4. Try the universal build script: `./build-msys2-universal.sh`

---

**Happy coding! 🚀**