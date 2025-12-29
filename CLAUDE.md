# CLAUDE.md - Project Guide for AI Assistants

This file provides context and instructions for AI assistants (like Claude) working on this project.

## Project Overview

This is a project to convert classic BASIC computer games from David Ahl's "BASIC Computer Games" book to C. The key differentiator from other ports is **100% compatibility with the original BASIC output**, including identical random number sequences.

### Key Requirements

1. **Use Interpreter Functions**: The C ports link against the Altair-C-Basic interpreter library, using its actual implementations of PRINT formatting, RND, string functions, etc. This guarantees identical output.

2. **Output Matching**: When given the same inputs, the C version must produce byte-for-byte identical output to the original BASIC program running in the Altair-C-Basic interpreter.

3. **Testing via Interpreter**: The `interpreter/` submodule runs original BASIC programs for comparison testing.

## Project Structure

```
basic-games/
├── interpreter/              # Git submodule: Altair-C-Basic interpreter
├── 00_Common/
│   └── c/
│       ├── basic_compat.h    # Compatibility API (uses interpreter)
│       ├── basic_compat.c    # Implementation wrapping interpreter
│       ├── basic_rnd.h       # Standalone RND (backup)
│       ├── basic_rnd.c       # Standalone RND implementation
│       └── CMakeLists.txt    # Build config - links interpreter
├── 00_Utilities/
│   ├── fetch_basic.sh        # Script to fetch original .bas files
│   ├── testing/
│   │   └── test_harness.py   # Test harness for BASIC vs C comparison
│   └── templates/
│       ├── game_CMakeLists.txt  # CMake template for games
│       └── game_template.c      # C code template using bc_* functions
├── 01_Acey_Ducey/            # First game folder
│   ├── aceyducey.bas         # Original BASIC source (fetch with script)
│   └── c/
│       ├── CMakeLists.txt    # Game-specific build
│       ├── aceyducey.c       # C implementation using basic_compat.h
│       └── test/
│           ├── input.txt     # Test input sequence
│           └── golden.txt    # Expected output from BASIC
├── 02_Amazing/               # Second game folder
│   └── c/
│       └── ...
├── ... (games 03-96)
└── CLAUDE.md                 # This file
```

## The Compatibility Layer (basic_compat.h)

The `basic_compat.h` header provides a clean C interface that wraps the interpreter's functions. **All games should use these bc_* functions** instead of standard C library functions for I/O and math:

```c
#include "basic_compat.h"

int main(void) {
    basic_compat_init(72);  // Initialize with terminal width

    bc_print_str_ln("Hello from BASIC!");
    bc_print_num_ln(42);
    double r = bc_rnd();     // Uses exact MS BASIC RNG

    basic_compat_cleanup();
    return 0;
}
```

### Why Link Against Interpreter?

The interpreter already implements:
- **Exact RND algorithm** with MBF (Microsoft Binary Format) arithmetic
- **PRINT number formatting** with correct leading/trailing spaces
- **TAB/SPC** column positioning
- **String functions** (LEFT$, MID$, RIGHT$, etc.)
- **All numeric functions** using MBF math

Rather than re-implementing these, we use the interpreter's code directly for guaranteed compatibility.

## Converting a Game

### Step 1: Fetch the Original BASIC

```bash
./00_Utilities/fetch_basic.sh 01_Acey_Ducey
```

This downloads the original `.bas` file from the coding-horror/basic-computer-games repository.

### Step 2: Analyze the BASIC Code

Read the `.bas` file carefully. Note:
- Variable names and their types (numeric vs string A$)
- GOSUB targets (convert to C functions)
- Use of RND (all random number generation)
- INPUT statements (what prompts, what types)
- PRINT formatting (TAB, semicolons, commas)

### Step 3: Create C Implementation

1. Copy templates:
   ```bash
   cp 00_Utilities/templates/game_CMakeLists.txt 01_Acey_Ducey/c/CMakeLists.txt
   cp 00_Utilities/templates/game_template.c 01_Acey_Ducey/c/aceyducey.c
   ```

2. Edit CMakeLists.txt: Set `GAME_NAME` to the game name

3. Convert BASIC to C line by line, using the bc_* functions

### Step 4: Build and Test

```bash
cd 01_Acey_Ducey/c
mkdir build && cd build
cmake ..
make
```

### Step 5: Compare Against BASIC

```bash
# Generate golden output (run BASIC with test input)
./00_Utilities/testing/test_harness.py 01_Acey_Ducey --generate-golden --input 01_Acey_Ducey/c/test/input.txt

# Test C version against golden
./00_Utilities/testing/test_harness.py 01_Acey_Ducey --test --input 01_Acey_Ducey/c/test/input.txt

# Test RND sequence compatibility
./00_Utilities/testing/test_harness.py 01_Acey_Ducey --test-rnd
```

## BASIC to C Conversion Reference

### Variables
- BASIC `A` → C `double a`
- BASIC `A$` → C `char a_str[256]`
- BASIC `A(10)` → C `double a[11]` (BASIC is 1-indexed, size+1)

### Statements - Use bc_* Functions!

| BASIC | C (using basic_compat.h) |
|-------|--------------------------|
| `PRINT "text"` | `bc_print_str_ln("text");` |
| `PRINT TAB(26);"text"` | `bc_tab(26); bc_print_str_ln("text");` |
| `PRINT X` | `bc_print_num_ln(x);` |
| `PRINT X;` | `bc_print_num_semi(x);` |
| `PRINT X,Y` | `bc_print_num_comma(x); bc_print_num_ln(y);` |
| `PRINT` | `bc_print_ln();` |
| `INPUT X` | `x = bc_input_num_default();` |
| `INPUT "prompt";X` | `x = bc_input_num("prompt");` |
| `INPUT A$` | `strcpy(a_str, bc_input_str_default());` |
| `LET X=5` | `x = 5;` |
| `GOTO 100` | `goto line_100;` |
| `GOSUB 200` | `sub_200();` |
| `RETURN` | `return;` (in function) |
| `IF X=5 THEN 100` | `if (x == 5) goto line_100;` |
| `IF X=5 THEN PRINT "Y"` | `if (x == 5) bc_print_str_ln("Y");` |
| `FOR I=1 TO 10` | `for (int i = 1; i <= 10; i++)` |
| `FOR I=1 TO 10 STEP 2` | `for (int i = 1; i <= 10; i += 2)` |
| `NEXT I` | `}` |
| `RND(1)` | `bc_rnd()` |
| `RND(0)` | `bc_rnd_arg(0)` |
| `RND(-X)` | `bc_rnd_arg(-x)` |
| `INT(X)` | `bc_int(x)` |
| `ABS(X)` | `bc_abs(x)` |
| `SQR(X)` | `bc_sqr(x)` |
| `SIN(X)` | `bc_sin(x)` |
| `COS(X)` | `bc_cos(x)` |
| `TAN(X)` | `bc_tan(x)` |
| `ATN(X)` | `bc_atn(x)` |
| `LOG(X)` | `bc_log(x)` |
| `EXP(X)` | `bc_exp(x)` |
| `SGN(X)` | `bc_sgn(x)` |
| `LEFT$(A$,N)` | `bc_left(a_str, n)` |
| `RIGHT$(A$,N)` | `bc_right(a_str, n)` |
| `MID$(A$,S,N)` | `bc_mid(a_str, s, n)` |
| `LEN(A$)` | `bc_len(a_str)` |
| `ASC(A$)` | `bc_asc(a_str)` |
| `CHR$(N)` | `bc_chr(n)` |
| `VAL(A$)` | `bc_val(a_str)` |
| `STR$(X)` | `bc_str(x)` |

### Important Notes

1. **Always use bc_* functions** for I/O and math - they use the interpreter's exact implementations

2. **BASIC line numbers become labels**: `100 PRINT "X"` → `line_100: bc_print_str_ln("X");`

3. **GOSUB becomes functions**: Create a function for each GOSUB target

4. **Array indexing**: BASIC uses 1-based indexing. Either:
   - Allocate size+1 and use 1-based indexing in C
   - Or subtract 1 from all indices

5. **String returns are temporary**: String functions like `bc_left()` return pointers to a static buffer. Copy immediately if you need to keep the value:
   ```c
   char saved[256];
   strcpy(saved, bc_left(str, 5));  // Copy before next bc_ call
   ```

6. **Initialize and cleanup**: Always call `basic_compat_init(72)` at start and `basic_compat_cleanup()` at end

## The Interpreter Submodule

The `interpreter/` directory contains the Altair-C-Basic interpreter. Key points:

- **Build**: `cd interpreter && mkdir build && cd build && cmake .. && make`
- **Run**: `./basic8k` to get interactive BASIC prompt
- **Load program**: `LOAD "filename.bas"` then `RUN`

### Key Interpreter Source Files

| File | Purpose |
|------|---------|
| `src/math/rnd.c` | RND implementation with exact algorithm |
| `src/math/mbf.c` | Microsoft Binary Format arithmetic |
| `src/statements/io.c` | PRINT/INPUT with exact formatting |
| `src/functions/string.c` | String functions (LEFT$, MID$, etc.) |
| `src/functions/numeric.c` | Numeric functions (SIN, COS, etc.) |
| `include/basic/basic.h` | Main API header |

## Testing Strategy

1. **RND Sequence Test**: Generate N random numbers in both BASIC and C, compare
2. **Golden File Test**: Run game with scripted inputs, compare outputs
3. **Interactive Test**: Play the game manually, verify behavior matches

## Commands Reference

```bash
# Build interpreter (needed for games)
cd interpreter && mkdir -p build && cd build && cmake .. && make
cd ../../..

# Fetch BASIC source for a game
./00_Utilities/fetch_basic.sh 43_Hammurabi

# Build a game
cd 43_Hammurabi/c && mkdir -p build && cd build && cmake .. && make

# Run tests
./00_Utilities/testing/test_harness.py 43_Hammurabi --test
./00_Utilities/testing/test_harness.py 43_Hammurabi --test-rnd --rnd-count 1000
```

## Game Status

Games are tracked with the following statuses:
- **Not started**: Empty `c/` directory
- **In progress**: Has `.c` file but not fully tested
- **Complete**: Passes all comparison tests

## Original Sources

- **coding-horror/basic-computer-games**: https://github.com/coding-horror/basic-computer-games
- **Altair-C-Basic interpreter**: https://github.com/journich/Altair-C-Basic
- **BASIC Computer Games book**: David Ahl, 1978
