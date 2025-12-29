# BASIC Computer Games - C Ports

C implementations of classic games from David Ahl's "BASIC Computer Games" (1978), with **100% output compatibility** to the original Microsoft BASIC programs.

## What Makes This Different

Unlike other modernization efforts that focus on "idiomatic" ports, this project prioritizes **exact reproduction** of the original game behavior:

- **Uses interpreter functions directly** - C games link against the [Altair-C-Basic](https://github.com/journich/Altair-C-Basic) interpreter library
- **Identical random number sequences** using the authentic Microsoft BASIC RND algorithm with MBF (Microsoft Binary Format) arithmetic
- **Exact output formatting** - PRINT, TAB, number formatting all use the interpreter's implementations
- **Verified via interpreter** - Compare C output against original BASIC running in the interpreter

## Quick Start

### Prerequisites

- CMake 3.16+
- C17-compatible compiler (GCC, Clang, or MSVC)
- Python 3.8+ (for testing)
- GitHub CLI (`gh`) for fetching BASIC sources

### Building

```bash
# Clone with submodules
git clone --recursive https://github.com/yourusername/basic-games-c.git
cd basic-games-c

# Build a game (example: Hammurabi)
cd 43_Hammurabi/c
mkdir build && cd build
cmake ..
make

# Run the game
./hammurabi
```

The CMake build automatically builds the interpreter library as needed.

### Testing

```bash
# Test that C output matches BASIC output
./00_Utilities/testing/test_harness.py 43_Hammurabi --test

# Test RND sequence compatibility
./00_Utilities/testing/test_harness.py 43_Hammurabi --test-rnd
```

## Project Structure

```
├── interpreter/          # Altair-C-Basic interpreter (submodule)
├── 00_Common/c/          # BASIC compatibility library (wraps interpreter)
│   ├── basic_compat.h    # API: bc_print_*, bc_rnd(), bc_input_*, etc.
│   └── basic_compat.c    # Implementation using interpreter
├── 00_Utilities/         # Scripts and templates
├── 01_Acey_Ducey/        # Game: Acey Ducey
│   ├── aceyducey.bas     # Original BASIC source
│   └── c/                # C implementation
├── 02_Amazing/           # Game: Amazing (maze generator)
├── ...                   # Games 03-96
└── CLAUDE.md             # AI assistant guide
```

## The Compatibility Layer

Games use a simple API that wraps the interpreter's functions:

```c
#include "basic_compat.h"

int main(void) {
    basic_compat_init(72);

    bc_tab(26);
    bc_print_str_ln("HAMMURABI");
    bc_print_ln();

    double acres = bc_input_num("HOW MANY ACRES");
    double r = bc_rnd();  // Exact MS BASIC random sequence

    basic_compat_cleanup();
    return 0;
}
```

### Available Functions

| BASIC | C Function |
|-------|------------|
| `PRINT "text"` | `bc_print_str_ln("text")` |
| `PRINT X` | `bc_print_num_ln(x)` |
| `PRINT TAB(N);` | `bc_tab(n)` |
| `INPUT X` | `bc_input_num_default()` |
| `RND(1)` | `bc_rnd()` |
| `INT(X)` | `bc_int(x)` |
| `LEFT$(A$,N)` | `bc_left(str, n)` |
| ... | (see CLAUDE.md for full list) |

## Why Link Against Interpreter?

The interpreter already implements everything with exact Microsoft BASIC behavior:

- **RND**: Two-stage table-based algorithm with MBF arithmetic
- **PRINT**: Correct leading/trailing spaces for numbers
- **TAB/SPC**: Exact column positioning
- **Math functions**: SIN, COS, etc. using MBF (not IEEE 754)
- **String functions**: LEFT$, MID$, RIGHT$, etc.

By using these directly, we guarantee 100% compatibility without re-implementing complex algorithms.

## Contributing

1. Pick an unconverted game
2. Run `./00_Utilities/fetch_basic.sh <game_folder>` to get the BASIC source
3. Create the C implementation using `basic_compat.h` functions
4. Ensure all tests pass
5. Submit a pull request

See `CLAUDE.md` for detailed conversion guidelines.

## License

MIT License

## Acknowledgments

- **David Ahl** - Original "BASIC Computer Games" book
- **coding-horror/basic-computer-games** - Inspiration and original BASIC sources
- **Tim Buchalka** - Altair-C-Basic interpreter
- **Bill Gates, Paul Allen, Monte Davidoff** - Original Altair BASIC
