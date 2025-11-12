# OptiCore Quick Start Guide

## Installation

### Windows (WSL - Recommended)

```bash
# Open PowerShell and start WSL
wsl

# Navigate to project
cd /mnt/c/Projects/Compiler

# Install build tools (if not already installed)
sudo apt update
sudo apt install build-essential

# Build OptiCore
make clean
make
```

### Linux

```bash
# Install build tools
sudo apt update
sudo apt install build-essential

# Build OptiCore
make clean
make
```

### Windows (MSYS2)

```bash
# Open MSYS2 MSYS terminal
# Install tools
pacman -S gcc make

# Build OptiCore
make clean
make
```

## Quick Test

```bash
# Test 1: Simple program
echo 'int main() { return 42; }' > test.c
./opticore test.c -o test
./test
echo $?  # Should output: 42

# Test 2: Hello World
cat > hello.c << 'EOF'
#include <stdio.h>
int main() {
    printf("Hello from OptiCore!\n");
    return 0;
}
EOF
./opticore hello.c -o hello
./hello

# Test 3: Run test suite
make test
```

## Common Commands

```bash
# Compile to executable
./opticore input.c -o output

# Compile to object file
./opticore -c input.c -o output.o

# Generate assembly
./opticore -S input.c -o output.s

# Preprocess only
./opticore -E input.c

# Show help
./opticore --help

# Clean build
make clean

# Run tests
make test

# Run full test suite (including self-compilation)
make test-all
```

## Troubleshooting

### "No such file or directory" errors
- Make sure you're in WSL or MSYS2, not regular Windows CMD/PowerShell
- OptiCore requires POSIX libraries not available in native Windows

### Build fails
```bash
# Clean and rebuild
make clean
make
```

### Tests fail
- Ensure you're using WSL or Linux (MSYS2 has assembly format issues)
- Check that gcc and make are installed

## Repository

**GitHub:** https://github.com/Kunalchandra007/OptiCore.git

## Support

For issues and questions, please visit the GitHub repository.
