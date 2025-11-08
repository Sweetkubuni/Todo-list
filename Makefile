# Makefile for TodoApp
# Works with MSYS2 (UCRT64, MINGW64, etc.) and Linux

CXX = g++
CXXFLAGS = `wx-config --cxxflags` -std=c++11
LDFLAGS = `wx-config --libs` -mwindows

# Detect platform
ifeq ($(OS),Windows_NT)
    TARGET = TodoApp.exe
    BUILD_SCRIPT = build-ucrt64.sh
    RM = rm -f
else
    TARGET = TodoApp
    BUILD_SCRIPT = build.sh
    RM = rm -f
endif

SOURCE = TodoApp.cpp

# Default target
all: $(TARGET)

# Build executable
$(TARGET): $(SOURCE)
	@echo "Building $(TARGET)..."
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE) $(LDFLAGS)
	@echo "✓ Build complete!"

# Build using build script
script:
	@chmod +x $(BUILD_SCRIPT)
	@./$(BUILD_SCRIPT)

# Clean built files
clean:
	@echo "Cleaning..."
	@$(RM) $(TARGET) TodoApp TodoApp.exe *.o
	@echo "✓ Clean complete!"

# Rebuild (clean + build)
rebuild: clean all

# Build and run
run: $(TARGET)
	@echo "Running $(TARGET)..."
	@./$(TARGET)

# Clean, rebuild, and run
fresh: clean all run

# Install dependencies (MSYS2 only)
deps:
	@echo "Installing dependencies..."
	@if [ "$$MSYSTEM" = "UCRT64" ]; then \
		pacman -S --needed mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-wxwidgets3.2-msw make; \
	elif [ "$$MSYSTEM" = "MINGW64" ]; then \
		pacman -S --needed mingw-w64-x86_64-toolchain mingw-w64-x86_64-wxwidgets3.2-msw make; \
	else \
		echo "Unknown MSYS2 environment. Install dependencies manually."; \
	fi

# Check dependencies
check:
	@echo "Checking dependencies..."
	@echo -n "Compiler: " && $(CXX) --version | head -n1 || echo "NOT FOUND"
	@echo -n "wxWidgets: " && wx-config --version || echo "NOT FOUND"
	@echo -n "Make: " && make --version | head -n1 || echo "NOT FOUND"

# Help
help:
	@echo "Available targets:"
	@echo "  make         - Build the application (default)"
	@echo "  make script  - Build using build script"
	@echo "  make clean   - Remove built files"
	@echo "  make rebuild - Clean and build"
	@echo "  make run     - Build and run"
	@echo "  make fresh   - Clean, rebuild, and run"
	@echo "  make deps    - Install dependencies (MSYS2)"
	@echo "  make check   - Check if dependencies are installed"
	@echo "  make help    - Show this help"

.PHONY: all script clean rebuild run fresh deps check help