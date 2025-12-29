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

static int G = 6;    /* Number of guesses */
static int N = 100;  /* Max number */

static void run_game(void) {
    int X, Q, A, B, R;
    char z_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 1-3: Title */
    bc_tab(34); bc_print_str_ln("TRAP");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 50-170: Instructions */
    bc_print_str("INSTRUCTIONS");
    strcpy(z_str, bc_input_str_default());
    if (bc_left(z_str, 1)[0] == 'Y') {
        bc_print_str("I AM THINKING OF A NUMBER BETWEEN 1 AND");
        bc_print_num_ln(N);
        bc_print_str_ln("TRY TO GUESS MY NUMBER. ON EACH GUESS,");
        bc_print_str_ln("YOU ARE TO ENTER 2 NUMBERS, TRYING TO TRAP");
        bc_print_str_ln("MY NUMBER BETWEEN THE TWO NUMBERS. I WILL");
        bc_print_str_ln("TELL YOU IF YOU HAVE TRAPPED MY NUMBER, IF MY");
        bc_print_str_ln("NUMBER IS LARGER THAN YOUR TWO NUMBERS, OR IF");
        bc_print_str_ln("MY NUMBER IS SMALLER THAN YOUR TWO NUMBERS.");
        bc_print_str_ln("IF YOU WANT TO GUESS ONE SINGLE NUMBER, TYPE");
        bc_print_str_ln("YOUR GUESS FOR BOTH YOUR TRAP NUMBERS.");
        bc_print_str("YOU GET");
        bc_print_num_semi(G);
        bc_print_str_ln("GUESSES TO GET MY NUMBER.");
    }

line_180:
    /* Line 180: Pick number */
    X = bc_int(N * bc_rnd()) + 1;

    /* Lines 190-330: Guessing loop */
    for (Q = 1; Q <= G; Q++) {
        bc_print_ln();
        bc_print_str("GUESS #");
        bc_print_num_semi(Q);
        A = (int)bc_input_num_default();
        B = (int)bc_input_num_default();

        /* Line 230: Check exact guess */
        if (A == B && X == A) goto line_400;

        /* Lines 240-250: Swap if needed */
        if (A > B) {
            R = A;
            A = B;
            B = R;
        }

        /* Lines 260-320: Check trap */
        if (A <= X && X <= B) {
            bc_print_str_ln("YOU HAVE TRAPPED MY NUMBER.");
        } else if (X < A) {
            bc_print_str_ln("MY NUMBER IS SMALLER THAN YOUR TRAP NUMBERS.");
        } else {
            bc_print_str_ln("MY NUMBER IS LARGER THAN YOUR TRAP NUMBERS.");
        }
    }

    /* Lines 340-345: Out of guesses */
    bc_print_str("SORRY, THAT'S");
    bc_print_num_semi(G);
    bc_print_str("GUESSES. THE NUMBER WAS");
    bc_print_num_ln(X);
    bc_print_ln();
    goto line_410;

line_400:
    bc_print_str_ln("YOU GOT IT!!!");

line_410:
    bc_print_ln();
    bc_print_str_ln("TRY AGAIN.");
    bc_print_ln();
    goto line_180;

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
