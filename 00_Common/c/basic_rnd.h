/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2025 Tim Buchalka
 *
 * Shared RND implementation for BASIC Computer Games C ports.
 * Uses the exact Microsoft BASIC RND algorithm from Altair 8K BASIC 4.0
 * to ensure identical random sequences with the original games.
 */

#ifndef BASIC_RND_H
#define BASIC_RND_H

#include <stdint.h>

/*
 * Microsoft Binary Format (MBF) 4-byte floating point.
 * This is NOT IEEE 754 - it uses different exponent bias and layout.
 */
typedef union {
    uint8_t byte_array[4];
    struct {
        uint8_t mantissa_lo;
        uint8_t mantissa_mid;
        uint8_t mantissa_hi;  /* Sign bit is bit 7 */
        uint8_t exponent;     /* Bias of 129 */
    } bytes;
    uint32_t word;
} mbf_t;

/*
 * RND state - tracks the three counters and last generated value.
 * Must be initialized with basic_rnd_init() before use.
 */
typedef struct {
    uint8_t counter1;
    uint8_t counter2;
    uint8_t counter3;
    mbf_t last_value;
} basic_rnd_state_t;

/*
 * Initialize RND state to the default seed.
 * Call this once before using basic_rnd().
 */
void basic_rnd_init(basic_rnd_state_t *state);

/*
 * Reset RND to the initial default seed.
 * Equivalent to starting a fresh BASIC session.
 */
void basic_rnd_reseed(basic_rnd_state_t *state);

/*
 * Generate random number following BASIC RND(X) semantics:
 *
 *   RND(X) where X > 0: Generate next random number in [0, 1)
 *   RND(X) where X = 0: Return last generated value
 *   RND(X) where X < 0: Seed from X, return new value
 *
 * Returns a double in the range [0, 1) matching BASIC output.
 */
double basic_rnd(basic_rnd_state_t *state, double arg);

/*
 * Convenience function: RND(1) - generate next random number.
 * Most games just call RND(1) repeatedly.
 */
double basic_rnd_next(basic_rnd_state_t *state);

/*
 * Generate random integer in range [1, max] inclusive.
 * Equivalent to: INT(max * RND(1)) + 1
 * This is the most common pattern in BASIC games.
 */
int basic_rnd_int(basic_rnd_state_t *state, int max);

/*
 * Generate random integer in range [min, max] inclusive.
 * Equivalent to: INT((max - min + 1) * RND(1)) + min
 */
int basic_rnd_range(basic_rnd_state_t *state, int min, int max);

#endif /* BASIC_RND_H */
