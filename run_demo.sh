#!/bin/bash

# OptiCore Demo Script
# This script compiles and runs the demo program to verify OptiCore is working

echo "=========================================="
echo "   OptiCore Compiler Demonstration"
echo "=========================================="
echo ""

# Check if opticore exists
if [ ! -f "./opticore" ]; then
    echo "❌ Error: opticore executable not found!"
    echo "Please run 'make' first to build OptiCore."
    exit 1
fi

echo "✓ OptiCore compiler found"
echo ""

# Check if demo.c exists
if [ ! -f "demo.c" ]; then
    echo "❌ Error: demo.c not found!"
    exit 1
fi

echo "✓ Test file (demo.c) found"
echo ""

# Compile the demo
echo "📝 Compiling demo.c with OptiCore..."
echo "Command: ./opticore demo.c -o demo"
echo ""

if ./opticore demo.c -o demo 2>&1 | grep -v "warning:"; then
    echo ""
    echo "✅ Compilation successful!"
else
    echo ""
    echo "❌ Compilation failed!"
    exit 1
fi

# Check if executable was created
if [ ! -f "./demo" ]; then
    echo "❌ Error: Executable not created!"
    exit 1
fi

echo ""
echo "=========================================="
echo "   Running Compiled Program"
echo "=========================================="
echo ""

# Run the demo
./demo

# Check exit code
if [ $? -eq 0 ]; then
    echo ""
    echo "=========================================="
    echo "✅ SUCCESS! OptiCore is working perfectly!"
    echo "=========================================="
    echo ""
    echo "What was tested:"
    echo "  ✓ Function definitions and calls"
    echo "  ✓ Recursive functions"
    echo "  ✓ Loops (for, while)"
    echo "  ✓ Conditional statements (if-else)"
    echo "  ✓ Structs"
    echo "  ✓ Arrays"
    echo "  ✓ Pointers"
    echo "  ✓ Arithmetic operations"
    echo "  ✓ Standard library (printf)"
    echo ""
    echo "Repository: https://github.com/Kunalchandra007/OptiCore.git"
else
    echo ""
    echo "❌ Program execution failed!"
    exit 1
fi

# Cleanup option
echo ""
read -p "Clean up compiled files? (y/n) " -n 1 -r
echo ""
if [[ $REPLY =~ ^[Yy]$ ]]; then
    rm -f demo demo.s
    echo "✓ Cleaned up"
fi
