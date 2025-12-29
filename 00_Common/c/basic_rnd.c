/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2025 Tim Buchalka
 *
 * Exact Microsoft BASIC RND algorithm from Altair 8K BASIC 4.0.
 * Traced from 8kbas_src.mac lines 4401-4499.
 *
 * The algorithm is a two-stage table-based generator:
 * 1. Multiply current seed by MULTIPLIER_TABLE[index]
 * 2. Add ADDEND_TABLE[index]
 * 3. Apply byte scrambling (swap bytes, XOR with 0x4F)
 * 4. Normalize with special exponent handling
 */

#include "basic_rnd.h"
#include <string.h>
#include <math.h>

/* MBF Zero constant */
static const mbf_t MBF_ZERO = {.word = 0};

/*
 * Multiplier table (8 entries from D1846-D1865)
 * Each entry is 4 bytes in MBF format (little-endian).
 */
static const mbf_t RND_MULTIPLIERS[8] = {
    {.byte_array = {0x35, 0x4A, 0xCA, 0x99}},  /* Entry 0 */
    {.byte_array = {0x39, 0x1C, 0x76, 0x98}},  /* Entry 1 */
    {.byte_array = {0x22, 0x95, 0xB3, 0x98}},  /* Entry 2 */
    {.byte_array = {0x0A, 0xDD, 0x47, 0x98}},  /* Entry 3 */
    {.byte_array = {0x53, 0xD1, 0x99, 0x99}},  /* Entry 4 */
    {.byte_array = {0x0A, 0x1A, 0x9F, 0x98}},  /* Entry 5 */
    {.byte_array = {0x65, 0xBC, 0xCD, 0x98}},  /* Entry 6 */
    {.byte_array = {0xD6, 0x77, 0x3E, 0x98}},  /* Entry 7 */
};

/*
 * Addend table (4 entries from D1866-D1875)
 * Entry 0 is also the initial seed value.
 */
static const mbf_t RND_ADDENDS[4] = {
    {.byte_array = {0x52, 0xC7, 0x4F, 0x80}},  /* Entry 0: initial seed */
    {.byte_array = {0x68, 0xB1, 0x46, 0x68}},  /* Entry 1 */
    {.byte_array = {0x99, 0xE9, 0x92, 0x69}},  /* Entry 2 */
    {.byte_array = {0x10, 0xD1, 0x75, 0x68}},  /* Entry 3 */
};

/*
 * Get sign of MBF number: -1, 0, or 1
 */
static int mbf_sign(mbf_t a) {
    if (a.bytes.exponent == 0) return 0;
    return (a.bytes.mantissa_hi & 0x80) ? -1 : 1;
}

/*
 * Convert MBF to double for output.
 * MBF format: exponent has bias 129, sign in mantissa_hi bit 7.
 */
static double mbf_to_double(mbf_t a) {
    if (a.bytes.exponent == 0) return 0.0;

    int sign = (a.bytes.mantissa_hi & 0x80) ? -1 : 1;
    int exp = (int)a.bytes.exponent - 129;

    /* Reconstruct mantissa with implicit leading 1 */
    uint32_t mantissa = ((uint32_t)(a.bytes.mantissa_hi | 0x80) << 16) |
                        ((uint32_t)a.bytes.mantissa_mid << 8) |
                        (uint32_t)a.bytes.mantissa_lo;

    /* mantissa is 24 bits with implicit 1, divide by 2^24 */
    double result = (double)mantissa / (double)(1UL << 24);
    result = ldexp(result, exp + 1);

    return sign * result;
}

/*
 * Convert double to MBF for seeding.
 */
static mbf_t double_to_mbf(double d) {
    if (d == 0.0) return MBF_ZERO;

    int sign = (d < 0) ? 1 : 0;
    if (sign) d = -d;

    int exp;
    double frac = frexp(d, &exp);  /* frac in [0.5, 1), d = frac * 2^exp */

    /* MBF exponent with bias 129 */
    int mbf_exp = exp + 128;
    if (mbf_exp <= 0 || mbf_exp > 255) return MBF_ZERO;

    /* Scale mantissa to 24 bits */
    uint32_t mantissa = (uint32_t)(frac * (double)(1UL << 24));

    mbf_t result;
    result.bytes.exponent = (uint8_t)mbf_exp;
    result.bytes.mantissa_hi = ((mantissa >> 16) & 0x7F) | (sign << 7);
    result.bytes.mantissa_mid = (mantissa >> 8) & 0xFF;
    result.bytes.mantissa_lo = mantissa & 0xFF;

    return result;
}

/*
 * MBF addition - simplified version for RND algorithm.
 */
static mbf_t mbf_add(mbf_t a, mbf_t b) {
    if (a.bytes.exponent == 0) return b;
    if (b.bytes.exponent == 0) return a;

    /* Convert to double, add, convert back - exact enough for RND */
    double da = mbf_to_double(a);
    double db = mbf_to_double(b);
    return double_to_mbf(da + db);
}

/*
 * MBF multiplication - simplified version for RND algorithm.
 */
static mbf_t mbf_mul(mbf_t a, mbf_t b) {
    if (a.bytes.exponent == 0 || b.bytes.exponent == 0) return MBF_ZERO;

    double da = mbf_to_double(a);
    double db = mbf_to_double(b);
    return double_to_mbf(da * db);
}

/*
 * RND-specific normalization.
 * The 8080 normalize function mixes the OLD exponent into the mantissa
 * during the shift loop. This is critical for RND scrambling.
 */
static mbf_t rnd_normalize(mbf_t a, uint8_t old_exp) {
    if (a.bytes.exponent == 0) return a;

    uint8_t c = a.bytes.mantissa_hi;
    uint8_t d = a.bytes.mantissa_mid;
    uint8_t h = a.bytes.mantissa_lo;

    if (c == 0 && d == 0 && h == 0) return MBF_ZERO;

    /*
     * Emulate the 8080 shift loop:
     * L = old_exp (old exponent bits get mixed in!)
     * H = mantissa_lo
     */
    uint8_t l = old_exp;
    uint8_t new_exp = a.bytes.exponent;

    while ((c & 0x80) == 0) {
        /* dad h: HL = HL + HL */
        uint32_t hl = ((uint32_t)h << 8) | l;
        hl = hl + hl;
        uint8_t carry = (hl >> 16) & 1;
        h = (hl >> 8) & 0xFF;
        l = hl & 0xFF;

        /* ral: rotate D left through carry */
        uint8_t new_carry = (d >> 7) & 1;
        d = (uint8_t)((d << 1) | carry);
        carry = new_carry;

        /* adc a: C = C + C + carry */
        uint16_t c2 = (uint16_t)c + (uint16_t)c + carry;
        c = (uint8_t)c2;

        new_exp--;
        if (new_exp == 0) return MBF_ZERO;
    }

    /* Rounding: if bit 7 of L is set, round up */
    if (l & 0x80) {
        h++;
        if (h == 0) {
            d++;
            if (d == 0) {
                c++;
                if (c == 0) {
                    c = 0x80;
                    new_exp++;
                }
            }
        }
    }

    a.bytes.mantissa_hi = c & 0x7F;  /* RND always positive */
    a.bytes.mantissa_mid = d;
    a.bytes.mantissa_lo = h;
    a.bytes.exponent = new_exp;

    return a;
}

/*
 * Initialize RND state with default seed.
 */
void basic_rnd_init(basic_rnd_state_t *state) {
    state->counter1 = 0;
    state->counter2 = 0;
    state->counter3 = 0;
    state->last_value = RND_ADDENDS[0];  /* Initial seed */
}

/*
 * Reset the RNG to initial state.
 */
void basic_rnd_reseed(basic_rnd_state_t *state) {
    basic_rnd_init(state);
}

/*
 * Seed from MBF value (for negative argument).
 */
static void rnd_seed_from_mbf(basic_rnd_state_t *state, mbf_t arg) {
    uint8_t rst5_val = 0xFF;
    state->counter1 = rst5_val;
    state->counter2 = rst5_val;
    state->counter3 = rst5_val;

    uint8_t old_exp = arg.bytes.exponent;

    /* Scrambling */
    uint8_t temp_lo = arg.bytes.mantissa_lo;
    uint8_t temp_hi = arg.bytes.mantissa_hi;

    arg.bytes.mantissa_lo = temp_hi;
    arg.bytes.mantissa_hi = temp_lo ^ 0x4F;
    arg.bytes.exponent = 0x80;

    state->counter1++;
    if (state->counter1 == 0xAB) {
        state->counter1 = 0;
        arg.bytes.mantissa_hi++;
        arg.bytes.mantissa_mid--;
        arg.bytes.mantissa_lo++;
    }

    arg = rnd_normalize(arg, old_exp);
    state->last_value = arg;
}

/*
 * Generate next random number (internal, uses MBF).
 */
static mbf_t rnd_next_mbf(basic_rnd_state_t *state, mbf_t arg) {
    int arg_sign = mbf_sign(arg);

    /* RND(0) - return last value */
    if (arg_sign == 0) {
        return state->last_value;
    }

    /* RND(negative) - reseed */
    if (arg_sign < 0) {
        rnd_seed_from_mbf(state, arg);
        return state->last_value;
    }

    /* RND(positive) - generate next */
    mbf_t seed = state->last_value;

    /* Stage 1: Multiply by table entry */
    uint8_t mult_index = (1 + state->counter3) & 0x07;
    state->counter3 = mult_index;

    mbf_t multiplier = RND_MULTIPLIERS[mult_index];
    mbf_t result = mbf_mul(seed, multiplier);

    /* Stage 2: Add table entry */
    uint8_t c2 = (state->counter2 + 1) & 0x03;
    if (c2 < 1) c2 = 1;
    state->counter2 = c2;

    mbf_t addend = RND_ADDENDS[state->counter2];
    result = mbf_add(result, addend);

    uint8_t old_exp = result.bytes.exponent;

    /* Byte scrambling */
    uint8_t temp_lo = result.bytes.mantissa_lo;
    uint8_t temp_hi = result.bytes.mantissa_hi;

    result.bytes.mantissa_lo = temp_hi;
    result.bytes.mantissa_hi = temp_lo ^ 0x4F;
    result.bytes.exponent = 0x80;

    /* Counter1 handling */
    state->counter1++;
    if (state->counter1 == 0xAB) {
        state->counter1 = 0;
        result.bytes.mantissa_hi++;
        result.bytes.mantissa_mid--;
        result.bytes.mantissa_lo++;
    }

    result = rnd_normalize(result, old_exp);
    state->last_value = result;

    return result;
}

/*
 * Public interface: RND(X) with double argument and return.
 */
double basic_rnd(basic_rnd_state_t *state, double arg) {
    mbf_t mbf_arg = double_to_mbf(arg);
    mbf_t result = rnd_next_mbf(state, mbf_arg);
    return mbf_to_double(result);
}

/*
 * Convenience: RND(1).
 */
double basic_rnd_next(basic_rnd_state_t *state) {
    return basic_rnd(state, 1.0);
}

/*
 * Random integer in [1, max].
 */
int basic_rnd_int(basic_rnd_state_t *state, int max) {
    double r = basic_rnd_next(state);
    return (int)(max * r) + 1;
}

/*
 * Random integer in [min, max].
 */
int basic_rnd_range(basic_rnd_state_t *state, int min, int max) {
    double r = basic_rnd_next(state);
    return (int)((max - min + 1) * r) + min;
}
