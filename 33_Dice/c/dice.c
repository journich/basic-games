/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2025 Tim Buchalka
 *
 * C port of a game from "BASIC Computer Games" edited by David H. Ahl (1978).
 * The original BASIC programs are Copyright (c) 1978 David H. Ahl.
 * https://en.wikipedia.org/wiki/BASIC_Computer_Games
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basic_compat.h"

static int F[13];  /* Frequency array (2-12) */

static void run_game(void) {
    int Q, X, S, A, B, R, V;
    char z_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-6: Title */
    bc_tab(34); bc_print_str_ln("DICE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 30-70: Instructions */
    bc_print_str_ln("THIS PROGRAM SIMULATES THE ROLLING OF A");
    bc_print_str_ln("PAIR OF DICE.");
    bc_print_str_ln("YOU ENTER THE NUMBER OF TIMES YOU WANT THE COMPUTER TO");
    bc_print_str_ln("'ROLL' THE DICE.  WATCH OUT, VERY LARGE NUMBERS TAKE");
    bc_print_str_ln("A LONG TIME.  IN PARTICULAR, NUMBERS OVER 5000.");

line_80:
    /* Lines 80-100: Initialize frequency array */
    for (Q = 1; Q <= 12; Q++) {
        F[Q] = 0;
    }

    /* Lines 110-120: Get number of rolls */
    bc_print_ln();
    bc_print_str("HOW MANY ROLLS");
    X = (int)bc_input_num_default();

    /* Lines 130-180: Roll dice */
    for (S = 1; S <= X; S++) {
        A = bc_int(6 * bc_rnd() + 1);
        B = bc_int(6 * bc_rnd() + 1);
        R = A + B;
        F[R] = F[R] + 1;
    }

    /* Lines 185-220: Print results */
    bc_print_ln();
    bc_print_str("TOTAL SPOTS");
    bc_tab(14);
    bc_print_str_ln("NUMBER OF TIMES");

    for (V = 2; V <= 12; V++) {
        bc_print_num_comma(V);
        bc_print_num_ln(F[V]);
    }

    /* Lines 221-224: Play again */
    bc_print_ln();
    bc_print_ln();
    bc_print_str("TRY AGAIN");
    strcpy(z_str, bc_input_str_default());
    if (strcmp(z_str, "YES") == 0) goto line_80;

    basic_compat_cleanup();
}

static void rnd_test_mode(int count) {
    basic_compat_init(72);
    for (int i = 0; i < count; i++) {
        bc_print_num_ln(bc_rnd());
    }
    basic_compat_cleanup();
}

int main(int argc, char *argv[]) {
    if (argc >= 3 && strcmp(argv[1], "--rnd-test") == 0) {
        int count = atoi(argv[2]);
        if (count > 0) {
            rnd_test_mode(count);
            return 0;
        }
    }
    run_game();
    return 0;
}
