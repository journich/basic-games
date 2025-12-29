/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2025 Tim Buchalka
 *
 * C port of a game from "BASIC Computer Games" edited by David H. Ahl (1978).
 * The original BASIC programs are Copyright (c) 1978 David H. Ahl.
 * https://en.wikipedia.org/wiki/BASIC_Computer_Games
 */


#include <string.h>
#include "basic_compat.h"

/* Function FNA(Z) = 30 * EXP(-Z*Z/100) */
static double fna(double z_val) {
    return 30 * bc_exp(-z_val * z_val / 100);
}

/* RND test mode */
static void rnd_test(void) {
    basic_compat_init(72);
    for (int i = 0; i < 100; i++) {
        bc_print_num_ln(bc_rnd());
    }
    basic_compat_cleanup();
}

int main(int argc, char *argv[]) {
    double x, y, y1, z;
    int l;

    /* Check for --rnd-test mode */
    if (argc > 1 && strcmp(argv[1], "--rnd-test") == 0) {
        rnd_test();
        return 0;
    }

    basic_compat_init(72);

    /* 1-3: Title */
    bc_tab(32); bc_print_str_ln("3D PLOT");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* 100: Extra blank line */
    bc_print_ln();

    /* 110: FOR X = -30 TO 30 STEP 1.5 */
    for (x = -30; x <= 30; x += 1.5) {
        /* 120: L = 0 */
        l = 0;

        /* 130: Y1 = 5 * INT(SQR(900-X*X)/5) */
        y1 = 5 * bc_int(bc_sqr(900 - x * x) / 5);

        /* 140: FOR Y = Y1 TO -Y1 STEP -5 */
        for (y = y1; y >= -y1; y -= 5) {
            /* 150: Z = INT(25 + FNA(SQR(X*X + Y*Y)) - 0.7*Y) */
            z = bc_int(25 + fna(bc_sqr(x * x + y * y)) - 0.7 * y);

            /* 160: IF Z <= L THEN 190 */
            if (z <= l) continue;

            /* 170: L = Z */
            l = (int)z;

            /* 180: PRINT TAB(Z);"*"; */
            bc_tab((int)z);
            bc_print_str("*");

            /* 190: NEXT Y */
        }

        /* 200: PRINT */
        bc_print_ln();

        /* 210: NEXT X */
    }

    /* 300: END */
    basic_compat_cleanup();
    return 0;
}
