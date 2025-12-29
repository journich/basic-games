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
#include <math.h>
#include "basic_compat.h"

static void print_blanks(void) {
    for (int H = 1; H <= 5; H++) {
        bc_print_ln();
    }
}

static void run_game(void) {
    int L, L1, G, M, N;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 1-3: Title */
    bc_tab(33); bc_print_str_ln("GUESS");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

line_4:
    /* Lines 4-7: Instructions */
    bc_print_str_ln("THIS IS A NUMBER GUESSING GAME. I'LL THINK");
    bc_print_str_ln("OF A NUMBER BETWEEN 1 AND ANY LIMIT YOU WANT.");
    bc_print_str_ln("THEN YOU HAVE TO GUESS WHAT IT IS.");
    bc_print_ln();

    /* Lines 8-9: Get limit */
    bc_print_str("WHAT LIMIT DO YOU WANT");
    L = (int)bc_input_num_default();

    /* Line 10 */
    bc_print_ln();

line_12:
    /* Line 11: Calculate optimal guesses (log base 2) */
    L1 = bc_int(bc_log(L) / bc_log(2)) + 1;

    /* Line 12 */
    bc_print_str("I'M THINKING OF A NUMBER BETWEEN 1 AND");
    bc_print_num_ln(L);

    /* Line 13 */
    G = 1;

    /* Lines 14-15 */
    bc_print_str_ln("NOW YOU TRY TO GUESS WHAT IT IS.");
    M = bc_int(L * bc_rnd() + 1);

line_20:
    N = (int)bc_input_num_default();

    /* Line 21 */
    if (N <= 0) {
        print_blanks();
        goto line_4;
    }

    /* Line 25 */
    if (N == M) goto line_50;

    /* Line 30 */
    G = G + 1;

    /* Lines 31-40 */
    if (N > M) {
        bc_print_str_ln("TOO HIGH. TRY A SMALLER ANSWER.");
    } else {
        bc_print_str_ln("TOO LOW. TRY A BIGGER ANSWER.");
    }
    goto line_20;

line_50:
    /* Line 50 */
    bc_print_str("THAT'S IT! YOU GOT IT IN");
    bc_print_num_semi(G);
    bc_print_str_ln("TRIES.");

    /* Lines 52-60 */
    if (G < L1) {
        bc_print_str("VERY ");
    } else if (G > L1) {
        bc_print_str("YOU SHOULD HAVE BEEN ABLE TO GET IT IN ONLY");
        bc_print_num_ln(L1);
        goto line_65;
    }
    bc_print_str_ln("GOOD.");

line_65:
    print_blanks();
    goto line_12;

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
