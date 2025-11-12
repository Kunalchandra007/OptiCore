# OptiCore: A Small C Compiler

**OptiCore** is a fully functional C11 compiler that implements most features of the C11 standard. Despite being a small compiler, OptiCore can compile real-world programs including [Git](https://git-scm.com/), [SQLite](https://sqlite.org), and [libpng](http://www.libpng.org/pub/png/libpng.html) without modifications. The generated executables pass their respective test suites, demonstrating OptiCore's capability to handle hundreds of thousands of lines of production C code.

## 🔗 Repository

**GitHub:** [https://github.com/Kunalchandra007/OptiCore.git](https://github.com/Kunalchandra007/OptiCore.git)

## 🎯 What is OptiCore?

OptiCore is a multi-pass C compiler designed with simplicity and readability in mind. It serves as both a practical compiler and an educational tool for understanding compiler construction. The codebase is intentionally written to be clear and approachable, making it an excellent resource for learning how compilers work.

## 🚀 Features

OptiCore supports almost all mandatory C11 features and many optional ones, including features often missing in small compilers:

- **Full Preprocessor** - Complete macro expansion and directive handling
- **Floating Point Types** - `float`, `double`, and `long double` (x87 80-bit)
- **Bit-fields** - Packed struct members
- **alloca()** - Stack-based dynamic allocation
- **Variable-Length Arrays (VLA)** - Runtime-sized arrays
- **Compound Literals** - Anonymous struct/array initialization
- **Thread-Local Variables** - `_Thread_local` storage
- **Atomic Variables** - `_Atomic` type qualifier
- **Common Symbols** - Tentative definitions
- **Designated Initializers** - Named member initialization
- **String Literal Prefixes** - L, u, U, and u8 strings
- **Struct Passing** - Functions that take/return structs by value (x86-64 SystemV ABI)

### Not Supported

- Complex numbers
- K&R-style function prototypes
- GCC-style inline assembly
- Digraphs and trigraphs (intentionally omitted)

## 🏗️ How OptiCore Works

OptiCore is a multi-pass compiler with four main stages:

### 1. Tokenization
The tokenizer (`tokenize.c`) takes source code as a string and breaks it into a stream of tokens (identifiers, keywords, operators, literals, etc.).

### 2. Preprocessing
The preprocessor (`preprocess.c`) handles:
- Macro expansion
- `#include` directives
- Conditional compilation (`#if`, `#ifdef`, etc.)
- File inclusion and header processing

### 3. Parsing
The recursive descent parser (`parse.c`) constructs an Abstract Syntax Tree (AST) from the token stream. During this phase:
- Syntax validation occurs
- Type information is added to each AST node
- Semantic analysis is performed

### 4. Code Generation
The code generator (`codegen.c`) traverses the AST and emits x86-64 assembly code following the SystemV ABI calling convention.

---

## 📖 Detailed Explanation: How OptiCore Works

### Architecture Overview

OptiCore is a **multi-pass compiler** that transforms C source code into executable machine code through four distinct phases. Unlike one-pass compilers that generate code while parsing, OptiCore builds intermediate representations that allow for better error checking and clearer code organization.

```
Source Code (.c) → Tokenizer → Preprocessor → Parser → Code Generator → Assembly (.s) → Assembler/Linker → Executable
```

### Phase 1: Tokenization (Lexical Analysis)

**File:** `tokenize.c`

The tokenizer is the first stage that reads raw source code and converts it into a stream of **tokens**. A token is the smallest meaningful unit in a programming language.

#### What Happens:
1. **Character Stream Processing**: Reads the source file character by character
2. **Pattern Recognition**: Identifies different token types:
   - **Keywords**: `int`, `if`, `while`, `return`, etc.
   - **Identifiers**: Variable and function names
   - **Operators**: `+`, `-`, `*`, `/`, `==`, `!=`, etc.
   - **Literals**: Numbers (`42`, `3.14`), strings (`"hello"`), characters (`'a'`)
   - **Punctuation**: `{`, `}`, `(`, `)`, `;`, `,`
3. **Whitespace Handling**: Skips spaces, tabs, and newlines (except for tracking line numbers for error messages)
4. **Comment Removal**: Strips out `//` and `/* */` comments
5. **String Literal Processing**: Handles escape sequences like `\n`, `\t`, `\"`

#### Example:
```c
int main() { return 42; }
```

Becomes a token stream:
```
[KEYWORD: int] [IDENTIFIER: main] [PUNCT: (] [PUNCT: )] [PUNCT: {] 
[KEYWORD: return] [NUMBER: 42] [PUNCT: ;] [PUNCT: }] [EOF]
```

#### Key Features:
- **UTF-8 Support**: Handles Unicode characters in identifiers and strings
- **Line Tracking**: Maintains file name and line number for each token (crucial for error messages)
- **Lookahead**: Can peek at the next token without consuming it

---

### Phase 2: Preprocessing

**File:** `preprocess.c`

The preprocessor handles all directives that start with `#` and performs text substitution before actual compilation begins.

#### What Happens:

**1. File Inclusion (`#include`)**
```c
#include <stdio.h>    // System header
#include "myfile.h"   // Local header
```
- Searches include paths for header files
- Recursively processes included files
- Prevents infinite loops with include guards

**2. Macro Expansion**
```c
#define PI 3.14159
#define MAX(a, b) ((a) > (b) ? (a) : (b))

float area = PI * r * r;        // Expands to: 3.14159 * r * r
int max_val = MAX(x, y);        // Expands to: ((x) > (y) ? (x) : (y))
```
- **Object-like macros**: Simple text replacement
- **Function-like macros**: Parameterized substitution
- **Variadic macros**: Macros with variable arguments (`__VA_ARGS__`)

**3. Conditional Compilation**
```c
#ifdef DEBUG
    printf("Debug mode\n");
#endif

#if defined(__linux__)
    // Linux-specific code
#elif defined(_WIN32)
    // Windows-specific code
#endif
```

**4. Predefined Macros**
OptiCore defines several built-in macros:
- `__opticore__`: Identifies the compiler
- `__FILE__`: Current source file name
- `__LINE__`: Current line number
- `__DATE__`: Compilation date
- `__TIME__`: Compilation time

#### Algorithm:
The preprocessor uses a sophisticated algorithm based on Dave Prossor's work:
1. **Token-based processing**: Works on tokens, not raw text
2. **Hideset tracking**: Prevents infinite macro expansion recursion
3. **Argument substitution**: Carefully handles macro parameters
4. **Stringification**: `#` operator converts arguments to strings
5. **Token pasting**: `##` operator concatenates tokens

---

### Phase 3: Parsing (Syntax Analysis)

**File:** `parse.c` (largest file, ~5000 lines)

The parser is the heart of the compiler. It reads the token stream and builds an **Abstract Syntax Tree (AST)** that represents the program's structure.

#### Parsing Technique: Recursive Descent

OptiCore uses a **recursive descent parser**, where each grammar rule is implemented as a function. This makes the code very readable and easy to understand.

#### Grammar Hierarchy (simplified):
```
program       → (declaration | function)*
function      → type identifier "(" params ")" "{" statement* "}"
statement     → "if" | "while" | "for" | "return" | expression ";"
expression    → assignment
assignment    → equality ("=" assignment)?
equality      → relational ("==" relational | "!=" relational)*
relational    → add ("<" add | ">" add | "<=" add | ">=" add)*
add           → mul ("+" mul | "-" mul)*
mul           → unary ("*" unary | "/" unary | "%" unary)*
unary         → ("+" | "-" | "*" | "&" | "!" | "~")? primary
primary       → number | identifier | "(" expression ")"
```

#### AST Node Structure

Each node in the AST contains:
```c
struct Node {
    NodeKind kind;      // Type of node (ADD, SUB, IF, WHILE, etc.)
    Type *ty;           // Data type (int, char*, struct foo, etc.)
    Token *tok;         // Original token (for error messages)
    Node *lhs, *rhs;    // Left and right children (for binary ops)
    Node *cond;         // Condition (for if/while)
    Node *then, *els;   // Then/else branches
    Node *body;         // Statement body
    // ... many more fields for different node types
};
```

#### Example: Parsing `x = y + 3;`

**Token Stream:**
```
[IDENT: x] [=] [IDENT: y] [+] [NUM: 3] [;]
```

**AST Generated:**
```
        ASSIGN
       /      \
    VAR(x)    ADD
             /   \
         VAR(y)  NUM(3)
```

#### Type System

During parsing, OptiCore performs **type checking** and adds type information to each node:

**1. Basic Types:**
- `void`, `char`, `short`, `int`, `long`
- `float`, `double`, `long double`
- `_Bool` (boolean)

**2. Derived Types:**
- **Pointers**: `int*`, `char**`
- **Arrays**: `int[10]`, `char[20]`
- **Functions**: `int (*func)(int, int)`
- **Structs/Unions**: `struct Point { int x, y; }`

**3. Type Qualifiers:**
- `const`: Immutable values
- `volatile`: Prevents optimization
- `_Atomic`: Thread-safe operations

**4. Type Conversions:**
- **Implicit conversions**: `int` → `long`, `float` → `double`
- **Pointer arithmetic**: `ptr + 1` advances by `sizeof(*ptr)` bytes
- **Usual arithmetic conversions**: Promotes smaller types in expressions

#### Scope Management

OptiCore maintains separate scopes for:
- **Variables**: Local, global, function parameters
- **Type definitions**: `typedef`, `struct`, `union`, `enum`
- **Tags**: Struct/union/enum tag names
- **Labels**: `goto` targets

Scopes are managed using a stack-based approach:
```c
{
    int x = 1;      // Scope 1
    {
        int x = 2;  // Scope 2 (shadows outer x)
        printf("%d", x);  // Prints 2
    }
    printf("%d", x);      // Prints 1
}
```

---

### Phase 4: Code Generation

**File:** `codegen.c`

The code generator traverses the AST and emits x86-64 assembly code. This is where the abstract representation becomes concrete machine instructions.

#### Target Architecture: x86-64

OptiCore generates code for the **x86-64 architecture** following the **System V ABI** (Application Binary Interface) used on Linux and Unix systems.

#### Register Usage

**General Purpose Registers:**
- `%rax`: Return value, accumulator
- `%rdi`, `%rsi`, `%rdx`, `%rcx`, `%r8`, `%r9`: First 6 function arguments
- `%rbx`, `%r12-r15`: Callee-saved (preserved across function calls)
- `%r10`, `%r11`: Temporary registers
- `%rsp`: Stack pointer
- `%rbp`: Base pointer (frame pointer)

**Floating Point Registers:**
- `%xmm0-%xmm7`: First 8 floating-point arguments and return values
- `%xmm8-%xmm15`: Additional floating-point registers

#### Stack Frame Layout

Each function gets a stack frame:
```
High Address
+------------------+
| Return Address   |  ← Pushed by CALL instruction
+------------------+
| Saved %rbp       |  ← Old base pointer
+------------------+  ← %rbp points here
| Local Variables  |
| ...              |
+------------------+
| Temporary Values |
+------------------+  ← %rsp points here
Low Address
```

#### Code Generation Process

**1. Function Prologue:**
```asm
push %rbp              # Save old base pointer
mov %rsp, %rbp         # Set new base pointer
sub $N, %rsp           # Allocate space for locals
```

**2. Expression Evaluation:**

For `x = y + 3;`:
```asm
mov -8(%rbp), %rax     # Load y into %rax
add $3, %rax           # Add 3 to %rax
mov %rax, -16(%rbp)    # Store result in x
```

**3. Control Flow:**

For `if (x > 0) { ... } else { ... }`:
```asm
mov -8(%rbp), %rax     # Load x
cmp $0, %rax           # Compare with 0
jle .L.else.1          # Jump if less or equal
# Then block code
jmp .L.end.1
.L.else.1:
# Else block code
.L.end.1:
```

**4. Function Calls:**

For `foo(a, b, c)`:
```asm
mov -8(%rbp), %rdi     # First arg in %rdi
mov -16(%rbp), %rsi    # Second arg in %rsi
mov -24(%rbp), %rdx    # Third arg in %rdx
call foo               # Call function
# Return value in %rax
```

**5. Function Epilogue:**
```asm
mov %rbp, %rsp         # Restore stack pointer
pop %rbp               # Restore base pointer
ret                    # Return to caller
```

#### Advanced Features

**1. Struct Passing:**
Small structs (≤16 bytes) are passed in registers. Larger structs are passed by reference.

**2. Variable-Length Arrays (VLA):**
```c
int n = 10;
int arr[n];  // Size determined at runtime
```
OptiCore allocates VLAs on the stack dynamically using `alloca()`.

**3. Thread-Local Storage:**
```c
_Thread_local int counter = 0;
```
Uses special assembly directives for thread-local variables.

**4. Atomic Operations:**
```c
_Atomic int counter;
counter++;  // Generates: lock addl $1, counter
```

**5. Floating-Point:**
Uses SSE2 instructions for `float` and `double`, x87 FPU for `long double`.

---

### Memory Management Philosophy

OptiCore has an unusual but intentional memory management strategy:

**No `free()` calls**: All memory allocated with `calloc()` is never freed. The memory is reclaimed when the compiler process exits.

**Why this works:**
1. **Short-lived process**: Compilers run for seconds, not hours
2. **Simplicity**: No need to track ownership or lifetimes
3. **Performance**: No time wasted on deallocation
4. **Precedent**: Other compilers like DMD (D language) use the same approach

**Memory usage:**
- Entire source file is read into memory
- All tokens are kept in memory
- Complete AST is built in memory
- For typical programs, total memory usage is modest (< 100 MB)

---

### Error Handling

OptiCore provides clear, helpful error messages:

```c
test.c:5:10: error: expected ';' after expression
    return 42
             ^
```

**Error message components:**
1. **File name**: `test.c`
2. **Line number**: `5`
3. **Column number**: `10`
4. **Error type**: `error` or `warning`
5. **Description**: Clear explanation
6. **Source context**: Shows the problematic line
7. **Caret indicator**: Points to the exact location

---

### Optimization (or Lack Thereof)

OptiCore **does not perform optimizations**. The generated code is straightforward but inefficient:

**Example:** `x = 1 + 2;`

**OptiCore generates:**
```asm
mov $1, %rax
mov %rax, -8(%rbp)
mov $2, %rax
mov %rax, -16(%rbp)
mov -8(%rbp), %rax
mov -16(%rbp), %rcx
add %rcx, %rax
mov %rax, -24(%rbp)
```

**Optimized version would be:**
```asm
mov $3, -24(%rbp)
```

**Why no optimization?**
- **Educational focus**: Easier to understand unoptimized code
- **Correctness first**: Optimizations can introduce bugs
- **Simplicity**: Keeps the codebase small and readable
- **Future work**: Optimization passes can be added later

---

### Compilation Pipeline Example

Let's trace a complete example through all phases:

**Source Code:**
```c
int square(int x) {
    return x * x;
}

int main() {
    int result = square(5);
    return result;
}
```

**After Tokenization:**
```
[int] [square] [(] [int] [x] [)] [{] [return] [x] [*] [x] [;] [}]
[int] [main] [(] [)] [{] [int] [result] [=] [square] [(] [5] [)] [;] [return] [result] [;] [}]
```

**After Preprocessing:**
(No changes in this simple example)

**After Parsing (AST):**
```
PROGRAM
├── FUNCTION: square
│   ├── Return Type: int
│   ├── Parameters: [int x]
│   └── Body:
│       └── RETURN
│           └── MUL
│               ├── VAR(x)
│               └── VAR(x)
└── FUNCTION: main
    ├── Return Type: int
    ├── Parameters: []
    └── Body:
        ├── VAR_DECL: result
        │   └── FUNCALL: square
        │       └── NUM(5)
        └── RETURN
            └── VAR(result)
```

**After Code Generation:**
```asm
.globl square
square:
    push %rbp
    mov %rsp, %rbp
    mov %rdi, -8(%rbp)      # Store parameter x
    mov -8(%rbp), %rax      # Load x
    imul -8(%rbp), %rax     # Multiply x * x
    jmp .L.return.square
.L.return.square:
    mov %rbp, %rsp
    pop %rbp
    ret

.globl main
main:
    push %rbp
    mov %rsp, %rbp
    sub $16, %rsp           # Allocate space for result
    mov $5, %rdi            # Argument for square
    call square
    mov %rax, -8(%rbp)      # Store return value in result
    mov -8(%rbp), %rax      # Load result
    jmp .L.return.main
.L.return.main:
    mov %rbp, %rsp
    pop %rbp
    ret
```

---

### Key Design Decisions

**1. Simplicity Over Cleverness**
- Direct implementations rather than abstract frameworks
- Duplicated code is acceptable if it improves readability
- Slow algorithms are fine for small inputs

**2. Readability First**
- Each commit in the original project teaches one concept
- Code is written for first-time readers, not experts
- Comments explain the "why," not just the "what"

**3. Practical Completeness**
- Supports enough C11 to compile real programs
- Missing features are rarely-used (complex numbers, K&R syntax)
- Focus on correctness over performance

**4. Educational Value**
- Every component is understandable
- No "magic" or hidden complexity
- Clear separation of concerns

---

### Limitations and Trade-offs

**What OptiCore Does Well:**
✅ Compiles most C11 code correctly
✅ Handles complex features (VLAs, atomics, TLS)
✅ Generates working executables
✅ Provides clear error messages
✅ Easy to understand and modify

**What OptiCore Doesn't Do:**
❌ Optimize code (2-3x slower than GCC)
❌ Support all platforms (x86-64 Linux only)
❌ Compile quickly (slower than production compilers)
❌ Handle all edge cases (some obscure C features missing)
❌ Provide IDE integration or tooling

---

### Learning from OptiCore

OptiCore is an excellent resource for learning:

**For Beginners:**
- See how a compiler works end-to-end
- Understand the relationship between C code and assembly
- Learn about parsing, type systems, and code generation

**For Intermediate Developers:**
- Study recursive descent parsing
- Understand x86-64 calling conventions
- Learn about preprocessor algorithms

**For Advanced Developers:**
- Reference implementation for C11 features
- Starting point for compiler experiments
- Example of clean, maintainable systems code

---

## 📦 Installation & Building

### Prerequisites

OptiCore requires a POSIX-compliant environment. Choose one of the following:

#### Option 1: WSL (Windows Subsystem for Linux) - Recommended for Windows
```bash
# Install WSL with Ubuntu
wsl --install

# Inside WSL, navigate to project
cd /mnt/c/path/to/OptiCore

# Install build tools
sudo apt update
sudo apt install build-essential

# Build OptiCore
make
```

#### Option 2: Linux (Ubuntu/Debian)
```bash
# Install build tools
sudo apt update
sudo apt install build-essential

# Build OptiCore
make
```

#### Option 3: MSYS2 (Windows)
```bash
# In MSYS2 MSYS terminal
pacman -S gcc make

# Build OptiCore
make
```

### Building

```bash
# Clean previous builds
make clean

# Build the compiler
make

# Run tests
make test

# Run full test suite including self-compilation
make test-all
```

## 🧪 Testing OptiCore

### Quick Test
```bash
# Create a simple C program
echo 'int main() { return 42; }' > test.c

# Compile with OptiCore
./opticore test.c -o test

# Run the compiled program
./test
echo $?  # Should output: 42
```

### Hello World Example
```bash
# Create hello.c
cat > hello.c << 'EOF'
#include <stdio.h>

int main() {
    printf("Hello from OptiCore!\n");
    return 0;
}
EOF

# Compile and run
./opticore hello.c -o hello
./hello
```

### Run Test Suite
```bash
# Run all built-in tests
make test

# Test self-compilation (OptiCore compiling itself)
make test-all
```

## 📁 Project Structure

```
OptiCore/
├── opticore.h       # Main header file with type definitions
├── main.c           # Entry point and command-line handling
├── tokenize.c       # Lexical analysis
├── preprocess.c     # Preprocessor implementation
├── parse.c          # Parser and AST construction
├── type.c           # Type system and type checking
├── codegen.c        # x86-64 assembly code generation
├── unicode.c        # UTF-8 encoding/decoding
├── hashmap.c        # Hash table implementation
├── strings.c        # String utilities
├── Makefile         # Build configuration
├── test/            # Test suite
└── include/         # Standard library headers
```

## 🎓 Design Philosophy

OptiCore prioritizes **simplicity and readability** over cleverness:

- **Straightforward Code** - Avoids overly abstract or clever implementations
- **Memory Management** - Uses `calloc` for all allocations, never calls `free` (suitable for short-lived compiler processes)
- **Simple Algorithms** - Prefers clarity over micro-optimizations
- **Minimal Abstractions** - Direct implementations rather than complex abstractions
- **Educational Value** - Every commit is carefully crafted for learning

## 🔧 Command-Line Usage

```bash
# Compile to executable
./opticore input.c -o output

# Compile to object file
./opticore -c input.c -o output.o

# Generate assembly
./opticore -S input.c -o output.s

# Preprocess only
./opticore -E input.c

# Multiple input files
./opticore file1.c file2.c -o program

# Include directories
./opticore -I/path/to/headers input.c -o output

# Help
./opticore --help
```

## ⚡ Performance

OptiCore does not include an optimization pass. The generated code is functional but unoptimized, typically 2-3x slower than GCC-optimized output. The focus is on correctness and code clarity rather than performance.

## 🖥️ Platform Support

OptiCore is developed and tested on:
- **Primary:** Ubuntu 20.04+ (x86-64)
- **Supported:** Most Linux distributions, WSL2, MSYS2
- **Architecture:** x86-64 only

## 📚 Learning Resources

OptiCore is an excellent educational resource for understanding:
- Compiler design and implementation
- C language semantics
- x86-64 assembly generation
- Type systems
- Parsing techniques

The codebase is intentionally written to be readable and educational. Each component is well-structured and documented.

## 🤝 Contributing

This project is maintained as an educational resource. The codebase is kept simple and clean for learning purposes.

### References
- [tcc](https://bellard.org/tcc/) - Tiny C Compiler by Fabrice Bellard
- [lcc](https://github.com/drh/lcc) - A retargetable C compiler
- [An Incremental Approach to Compiler Construction](http://scheme2006.cs.uchicago.edu/11-ghuloum.pdf) - Paper by Abdulaziz Ghuloum

## 📞 Contact 

**Repository:** [https://github.com/Kunalchandra007/OptiCore.git](https://github.com/Kunalchandra007/OptiCore.git)

---

*OptiCore - A small, educational C compiler that actually 