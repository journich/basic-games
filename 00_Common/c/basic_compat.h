/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2025 Tim Buchalka
 *
 * BASIC Compatibility Layer for C Ports
 *
 * This header provides a simplified interface to the Altair-C-Basic
 * interpreter's functions for use in C ports of BASIC games. By using
 * the interpreter's actual implementations, we guarantee 100% output
 * compatibility with the original BASIC programs.
 *
 * USAGE:
 *   1. Include this header in your game
 *   2. Call basic_compat_init() at program start
 *   3. Use the bc_* functions for BASIC-compatible behavior
 *   4. Call basic_compat_cleanup() at program end
 *
 * LINKING:
 *   Games link against the interpreter's core library (basic8k_core)
 *   which provides the actual implementations.
 */

#ifndef BASIC_COMPAT_H
#define BASIC_COMPAT_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* Include interpreter types if building with it */
#ifdef USE_INTERPRETER
#include "basic/basic.h"
#include "basic/mbf.h"
#else
/* Standalone mode - provide minimal type definitions */
typedef union {
    uint8_t byte_array[4];
    struct {
        uint8_t mantissa_lo;
        uint8_t mantissa_mid;
        uint8_t mantissa_hi;
        uint8_t exponent;
    } bytes;
    uint32_t word;
} mbf_t;
#endif

/* ============================================================================
 * INITIALIZATION
 * ============================================================================ */

/**
 * Initialize the BASIC compatibility layer.
 * Must be called before using any other bc_* functions.
 *
 * @param terminal_width  Terminal width for TAB/column tracking (default: 72)
 * @return true on success, false on failure
 */
bool basic_compat_init(int terminal_width);

/**
 * Clean up and free resources.
 * Call at program end.
 */
void basic_compat_cleanup(void);

/* ============================================================================
 * RANDOM NUMBER GENERATION (RND)
 *
 * The most critical function for game compatibility. Uses the exact
 * Microsoft BASIC algorithm with MBF arithmetic.
 * ============================================================================ */

/**
 * RND(1) - Generate next random number in [0, 1).
 * This is the most common usage in games.
 */
double bc_rnd(void);

/**
 * RND(X) - Full RND semantics:
 *   X > 0: Generate next random number
 *   X = 0: Return last generated value
 *   X < 0: Seed generator and return new value
 */
double bc_rnd_arg(double arg);

/**
 * Generate random integer in range [1, max].
 * Equivalent to: INT(max * RND(1)) + 1
 */
int bc_rnd_int(int max);

/**
 * Generate random integer in range [min, max].
 * Equivalent to: INT((max - min + 1) * RND(1)) + min
 */
int bc_rnd_range(int min, int max);

/**
 * Reseed RND to initial state (like starting fresh BASIC session).
 */
void bc_rnd_reset(void);

/* ============================================================================
 * NUMERIC OUTPUT (PRINT)
 *
 * BASIC prints numbers with specific formatting:
 * - Leading space for positive, minus for negative
 * - Trailing space after number
 * - Scientific notation for very large/small numbers
 * ============================================================================ */

/**
 * Print a number in BASIC format.
 * Includes leading space (for +) or minus, and trailing space.
 */
void bc_print_num(double value);

/**
 * Print a number followed by newline.
 */
void bc_print_num_ln(double value);

/**
 * Print a number with semicolon (no newline, no zone advance).
 */
void bc_print_num_semi(double value);

/**
 * Print a number with comma (advance to next print zone).
 * Zones are 14 characters wide.
 */
void bc_print_num_comma(double value);

/* ============================================================================
 * STRING OUTPUT
 * ============================================================================ */

/**
 * Print a string (no automatic spacing like numbers).
 */
void bc_print_str(const char *str);

/**
 * Print a string followed by newline.
 */
void bc_print_str_ln(const char *str);

/**
 * Print newline only (like PRINT with no arguments).
 */
void bc_print_ln(void);

/* ============================================================================
 * TAB AND COLUMN CONTROL
 * ============================================================================ */

/**
 * TAB(n) - Move to column n.
 * If already past column n, moves to next line first.
 * Column numbering matches BASIC (typically 0-based in original).
 */
void bc_tab(int column);

/**
 * SPC(n) - Output n spaces.
 */
void bc_spc(int count);

/**
 * POS(0) - Return current column position.
 */
int bc_pos(void);

/* ============================================================================
 * INPUT
 * ============================================================================ */

/**
 * INPUT with prompt - read a number.
 * Displays prompt, reads line, converts to number.
 * Returns 0 on invalid input (like original BASIC).
 */
double bc_input_num(const char *prompt);

/**
 * INPUT with prompt - read a string.
 * Displays prompt, reads line into buffer.
 * Returns pointer to buffer (valid until next input call).
 */
const char *bc_input_str(const char *prompt);

/**
 * INPUT without prompt - read a number.
 * Displays "? " prompt.
 */
double bc_input_num_default(void);

/**
 * INPUT without prompt - read a string.
 * Displays "? " prompt.
 */
const char *bc_input_str_default(void);

/* ============================================================================
 * NUMERIC FUNCTIONS
 *
 * These match BASIC's behavior exactly, including edge cases.
 * ============================================================================ */

/**
 * INT(X) - Floor function (toward negative infinity).
 */
int bc_int(double x);

/**
 * SGN(X) - Sign function: -1, 0, or 1.
 */
int bc_sgn(double x);

/**
 * ABS(X) - Absolute value.
 */
double bc_abs(double x);

/**
 * SQR(X) - Square root.
 */
double bc_sqr(double x);

/**
 * SIN(X), COS(X), TAN(X), ATN(X) - Trig functions.
 * Arguments/results in radians.
 */
double bc_sin(double x);
double bc_cos(double x);
double bc_tan(double x);
double bc_atn(double x);

/**
 * LOG(X) - Natural logarithm.
 */
double bc_log(double x);

/**
 * EXP(X) - e^x.
 */
double bc_exp(double x);

/* ============================================================================
 * STRING FUNCTIONS
 * ============================================================================ */

/**
 * LEFT$(A$, N) - Get leftmost N characters.
 * Returns pointer to static buffer (valid until next string function call).
 */
const char *bc_left(const char *str, int n);

/**
 * RIGHT$(A$, N) - Get rightmost N characters.
 */
const char *bc_right(const char *str, int n);

/**
 * MID$(A$, S, N) - Get N characters starting at position S (1-based).
 */
const char *bc_mid(const char *str, int start, int n);

/**
 * MID$(A$, S) - Get characters from position S to end.
 */
const char *bc_mid_to_end(const char *str, int start);

/**
 * LEN(A$) - Get string length.
 */
int bc_len(const char *str);

/**
 * ASC(A$) - Get ASCII code of first character.
 */
int bc_asc(const char *str);

/**
 * CHR$(N) - Create single-character string from ASCII code.
 */
const char *bc_chr(int code);

/**
 * VAL(A$) - Convert string to number.
 */
double bc_val(const char *str);

/**
 * STR$(X) - Convert number to string.
 */
const char *bc_str(double x);

/**
 * String concatenation (A$ + B$).
 */
const char *bc_concat(const char *a, const char *b);

/**
 * String comparison - returns <0, 0, >0 like strcmp.
 * Matches BASIC's comparison behavior.
 */
int bc_strcmp(const char *a, const char *b);

/* ============================================================================
 * DATA/READ SUPPORT
 *
 * For games that use DATA statements, provide a simple mechanism.
 * ============================================================================ */

/**
 * Initialize DATA with an array of string values.
 * Values are converted to numbers as needed by bc_read_num().
 */
void bc_data_init(const char **values, int count);

/**
 * READ next numeric value from DATA.
 */
double bc_read_num(void);

/**
 * READ next string value from DATA.
 */
const char *bc_read_str(void);

/**
 * RESTORE - reset DATA pointer to beginning.
 */
void bc_restore(void);

#endif /* BASIC_COMPAT_H */
