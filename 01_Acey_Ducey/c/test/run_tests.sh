#!/bin/bash
#
# Test suite for Acey Ducey C port
# Compares output against the original BASIC running in Altair-C-Basic interpreter
#

set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
GAME_DIR="$(dirname "$SCRIPT_DIR")"
REPO_ROOT="$(cd "$GAME_DIR/../.." && pwd)"
INTERPRETER="$REPO_ROOT/interpreter/build/basic8k"
C_GAME="$GAME_DIR/build/aceyducey"
BASIC_SRC="$REPO_ROOT/01_Acey_Ducey/aceyducey.bas"

PASS=0
FAIL=0

# Colors (if terminal supports it)
RED='\033[0;31m'
GREEN='\033[0;32m'
NC='\033[0m' # No Color

check_prereqs() {
    if [ ! -x "$INTERPRETER" ]; then
        echo "ERROR: Interpreter not found at $INTERPRETER"
        echo "Build it with: cd $REPO_ROOT/interpreter && mkdir -p build && cd build && cmake .. && make"
        exit 1
    fi

    if [ ! -x "$C_GAME" ]; then
        echo "ERROR: C game not found at $C_GAME"
        echo "Build it with: cd $GAME_DIR && mkdir -p build && cd build && cmake .. && make"
        exit 1
    fi

    if [ ! -f "$BASIC_SRC" ]; then
        echo "ERROR: BASIC source not found at $BASIC_SRC"
        echo "Fetch it with: $REPO_ROOT/00_Utilities/fetch_basic.sh 01_Acey_Ducey"
        exit 1
    fi
}

run_basic() {
    local input="$1"
    (cat "$BASIC_SRC"; sleep 0.3; echo "RUN"; echo "$input") | \
        timeout 30 "$INTERPRETER" 2>&1 | \
        sed -n '/ACEY DUCEY/,$p' | \
        sed '$d'  # Remove trailing OK
}

run_c() {
    local input="$1"
    echo "$input" | "$C_GAME" 2>&1
}

test_output_match() {
    local name="$1"
    local input="$2"

    echo -n "Testing: $name... "

    local basic_out=$(run_basic "$input")
    local c_out=$(run_c "$input")

    if [ "$basic_out" = "$c_out" ]; then
        echo -e "${GREEN}PASS${NC}"
        ((PASS++))
        return 0
    else
        echo -e "${RED}FAIL${NC}"
        echo "  BASIC output:"
        echo "$basic_out" | head -10 | sed 's/^/    /'
        echo "  C output:"
        echo "$c_out" | head -10 | sed 's/^/    /'
        ((FAIL++))
        return 1
    fi
}

test_rnd_sequence() {
    local count="${1:-100}"

    echo -n "Testing: RND sequence ($count values)... "

    # Generate BASIC RND sequence
    local basic_prog="10 FOR I=1 TO $count
20 PRINT RND(1)
30 NEXT I
RUN"
    # Match lines starting with whitespace followed by a number (including scientific notation)
    local basic_rnd=$(echo "$basic_prog" | timeout 30 "$INTERPRETER" 2>&1 | grep -E '^\s+[0-9\.]')

    # Generate C RND sequence
    local c_rnd=$("$C_GAME" --rnd-test "$count" 2>&1)

    if [ "$basic_rnd" = "$c_rnd" ]; then
        echo -e "${GREEN}PASS${NC}"
        ((PASS++))
        return 0
    else
        echo -e "${RED}FAIL${NC}"
        echo "  First 5 BASIC values:"
        echo "$basic_rnd" | head -5 | sed 's/^/    /'
        echo "  First 5 C values:"
        echo "$c_rnd" | head -5 | sed 's/^/    /'
        ((FAIL++))
        return 1
    fi
}

main() {
    echo "================================================"
    echo "Acey Ducey - C Port Test Suite"
    echo "================================================"
    echo ""

    check_prereqs

    echo "Running tests..."
    echo ""

    # Test 1: Quick loss (bet all, lose, quit)
    test_output_match "Quick loss" $'100\nNO'

    # Test 2: RND sequence (critical for game compatibility)
    test_rnd_sequence 10
    test_rnd_sequence 100

    echo ""
    echo "================================================"
    echo "Results: ${GREEN}$PASS passed${NC}, ${RED}$FAIL failed${NC}"
    echo "================================================"

    if [ $FAIL -gt 0 ]; then
        exit 1
    fi
}

main "$@"
