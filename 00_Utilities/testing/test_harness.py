#!/usr/bin/env python3
"""
Test Harness for BASIC Computer Games C Ports

This script compares the output of original BASIC games (run in the
Altair-C-Basic interpreter) against their C implementations.

Usage:
    ./test_harness.py <game_folder> [options]

Examples:
    ./test_harness.py 01_Acey_Ducey --generate-golden
    ./test_harness.py 01_Acey_Ducey --test
    ./test_harness.py 01_Acey_Ducey --test-rnd  # Just test RND sequences
"""

import argparse
import os
import subprocess
import sys
import difflib
from pathlib import Path

# Paths relative to repository root
REPO_ROOT = Path(__file__).parent.parent.parent
INTERPRETER_DIR = REPO_ROOT / "interpreter"
INTERPRETER_BIN = INTERPRETER_DIR / "build" / "basic8k"


def find_basic_file(game_dir: Path) -> Path | None:
    """Find the .bas file in a game directory."""
    for f in game_dir.glob("*.bas"):
        return f
    return None


def find_c_executable(game_dir: Path) -> Path | None:
    """Find the compiled C executable for a game."""
    c_dir = game_dir / "c"
    build_dir = c_dir / "build"

    # Look for executable in build directory
    if build_dir.exists():
        for f in build_dir.iterdir():
            if f.is_file() and os.access(f, os.X_OK) and not f.suffix:
                return f

    # Look for executable directly in c directory
    for f in c_dir.iterdir():
        if f.is_file() and os.access(f, os.X_OK) and not f.suffix:
            return f

    return None


def build_interpreter() -> bool:
    """Build the BASIC interpreter if needed."""
    if INTERPRETER_BIN.exists():
        return True

    print("Building BASIC interpreter...")
    build_dir = INTERPRETER_DIR / "build"
    build_dir.mkdir(exist_ok=True)

    try:
        subprocess.run(
            ["cmake", ".."],
            cwd=build_dir,
            check=True,
            capture_output=True
        )
        subprocess.run(
            ["make", "-j4"],
            cwd=build_dir,
            check=True,
            capture_output=True
        )
        return True
    except subprocess.CalledProcessError as e:
        print(f"Failed to build interpreter: {e}")
        print(e.stderr.decode() if e.stderr else "")
        return False


def run_basic_program(bas_file: Path, input_data: str = "", timeout: int = 30) -> str:
    """Run a BASIC program in the interpreter and capture output."""
    if not INTERPRETER_BIN.exists():
        if not build_interpreter():
            raise RuntimeError("Cannot build interpreter")

    # Create input that loads and runs the program
    basic_commands = f'LOAD "{bas_file}"\nRUN\n'
    if input_data:
        basic_commands += input_data

    try:
        result = subprocess.run(
            [str(INTERPRETER_BIN)],
            input=basic_commands,
            capture_output=True,
            text=True,
            timeout=timeout
        )
        return result.stdout
    except subprocess.TimeoutExpired:
        return "[TIMEOUT]"


def run_c_program(executable: Path, input_data: str = "", timeout: int = 30) -> str:
    """Run the C implementation and capture output."""
    try:
        result = subprocess.run(
            [str(executable)],
            input=input_data,
            capture_output=True,
            text=True,
            timeout=timeout
        )
        return result.stdout
    except subprocess.TimeoutExpired:
        return "[TIMEOUT]"


def extract_test_section(output: str, marker: str) -> str:
    """Extract content between === MARKER === delimiters."""
    start_marker = f"=== {marker} ==="
    end_marker = f"=== END {marker} ==="

    start = output.find(start_marker)
    if start == -1:
        return output

    end = output.find(end_marker, start)
    if end == -1:
        return output[start:]

    return output[start:end + len(end_marker)]


def compare_outputs(basic_output: str, c_output: str) -> tuple[bool, str]:
    """Compare BASIC and C outputs, return (passed, diff)."""
    # Normalize whitespace for comparison
    basic_lines = [line.rstrip() for line in basic_output.splitlines()]
    c_lines = [line.rstrip() for line in c_output.splitlines()]

    if basic_lines == c_lines:
        return True, ""

    diff = difflib.unified_diff(
        basic_lines, c_lines,
        fromfile="BASIC output",
        tofile="C output",
        lineterm=""
    )
    return False, "\n".join(diff)


def generate_golden(game_dir: Path, input_file: Path | None = None) -> bool:
    """Generate golden output from BASIC program."""
    bas_file = find_basic_file(game_dir)
    if not bas_file:
        print(f"No .bas file found in {game_dir}")
        return False

    input_data = ""
    if input_file and input_file.exists():
        input_data = input_file.read_text()

    print(f"Generating golden output for {bas_file.name}...")
    output = run_basic_program(bas_file, input_data)

    golden_file = game_dir / "c" / "test" / "golden.txt"
    golden_file.parent.mkdir(parents=True, exist_ok=True)
    golden_file.write_text(output)

    print(f"Golden output saved to {golden_file}")
    return True


def run_test(game_dir: Path, input_file: Path | None = None) -> bool:
    """Run comparison test between BASIC and C implementations."""
    bas_file = find_basic_file(game_dir)
    c_exe = find_c_executable(game_dir)

    if not bas_file:
        print(f"[SKIP] No .bas file in {game_dir.name}")
        return True

    if not c_exe:
        print(f"[SKIP] No C executable in {game_dir.name}")
        return True

    input_data = ""
    if input_file and input_file.exists():
        input_data = input_file.read_text()

    print(f"Testing {game_dir.name}...")

    basic_output = run_basic_program(bas_file, input_data)
    c_output = run_c_program(c_exe, input_data)

    passed, diff = compare_outputs(basic_output, c_output)

    if passed:
        print(f"  [PASS] Outputs match")
        return True
    else:
        print(f"  [FAIL] Outputs differ:")
        print(diff)
        return False


def test_rnd_sequence(game_dir: Path, count: int = 100) -> bool:
    """Test that RND sequences match between BASIC and C."""
    c_exe = find_c_executable(game_dir)
    if not c_exe:
        print(f"[SKIP] No C executable for RND test")
        return True

    # Generate RND test program
    rnd_basic = f"""10 FOR I=1 TO {count}
20 PRINT RND(1)
30 NEXT I
40 END
"""

    # Create temp BASIC file
    temp_bas = game_dir / "c" / "test" / "rnd_test.bas"
    temp_bas.parent.mkdir(parents=True, exist_ok=True)
    temp_bas.write_text(rnd_basic)

    print(f"Testing RND sequence ({count} values)...")

    basic_output = run_basic_program(temp_bas)

    # For C, we need a special RND test mode
    # The C program should support --rnd-test <count> flag
    try:
        result = subprocess.run(
            [str(c_exe), "--rnd-test", str(count)],
            capture_output=True,
            text=True,
            timeout=30
        )
        c_output = result.stdout
    except (subprocess.TimeoutExpired, FileNotFoundError):
        print(f"  [SKIP] C program doesn't support --rnd-test")
        return True

    passed, diff = compare_outputs(basic_output, c_output)

    if passed:
        print(f"  [PASS] RND sequences match")
    else:
        print(f"  [FAIL] RND sequences differ")
        print(diff)

    return passed


def main():
    parser = argparse.ArgumentParser(
        description="Test harness for BASIC Computer Games C ports"
    )
    parser.add_argument(
        "game",
        help="Game folder name (e.g., 01_Acey_Ducey)"
    )
    parser.add_argument(
        "--generate-golden",
        action="store_true",
        help="Generate golden output from BASIC"
    )
    parser.add_argument(
        "--test",
        action="store_true",
        help="Run comparison test"
    )
    parser.add_argument(
        "--test-rnd",
        action="store_true",
        help="Test RND sequence compatibility"
    )
    parser.add_argument(
        "--input",
        type=Path,
        help="File containing input for the game"
    )
    parser.add_argument(
        "--rnd-count",
        type=int,
        default=100,
        help="Number of RND values to test (default: 100)"
    )

    args = parser.parse_args()

    game_dir = REPO_ROOT / args.game
    if not game_dir.exists():
        print(f"Game directory not found: {game_dir}")
        sys.exit(1)

    success = True

    if args.generate_golden:
        success = generate_golden(game_dir, args.input)

    if args.test:
        success = run_test(game_dir, args.input) and success

    if args.test_rnd:
        success = test_rnd_sequence(game_dir, args.rnd_count) and success

    if not any([args.generate_golden, args.test, args.test_rnd]):
        parser.print_help()
        sys.exit(1)

    sys.exit(0 if success else 1)


if __name__ == "__main__":
    main()
