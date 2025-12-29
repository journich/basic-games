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

static void run_game(void) {
    int A = 100;  /* Limit on number */
    int M = 7;    /* Number of guesses */
    int X, K, G, D, N;
    char a_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(34); bc_print_str_ln("STARS");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 170: Ask for instructions */
    strcpy(a_str, bc_input_str("DO YOU WANT INSTRUCTIONS"));

    /* Lines 190-260: Print instructions if wanted */
    if (bc_left(a_str, 1)[0] != 'N') {
        bc_print_str("I AM THINKING OF A WHOLE NUMBER FROM 1 TO");
        bc_print_num_ln(A);
        bc_print_str_ln("TRY TO GUESS MY NUMBER.  AFTER YOU GUESS, I");
        bc_print_str_ln("WILL TYPE ONE OR MORE STARS (*).  THE MORE");
        bc_print_str_ln("STARS I TYPE, THE CLOSER YOU ARE TO MY NUMBER.");
        bc_print_str_ln("ONE STAR (*) MEANS FAR AWAY, SEVEN STARS (*******)");
        bc_print_str("MEANS REALLY CLOSE!  YOU GET");
        bc_print_num_semi(M);
        bc_print_str_ln("GUESSES.");
    }

line_280:
    /* Lines 280-310: New game */
    bc_print_ln();
    bc_print_ln();
    X = bc_int(A * bc_rnd() + 1);
    bc_print_str_ln("OK, I AM THINKING OF A NUMBER, START GUESSING.");

    /* Lines 330-530: Guessing loop */
    for (K = 1; K <= M; K++) {
        bc_print_ln();
        bc_print_str("YOUR GUESS");
        G = (int)bc_input_num_default();

        /* Line 370: Check for win */
        if (G == X) goto line_600;

        /* Lines 380-510: Print stars based on distance */
        D = bc_abs(G - X);

        /* Print stars - closer = more stars (fall-through pattern) */
        if (D < 64) {
            if (D < 32) {
                if (D < 16) {
                    if (D < 8) {
                        if (D < 4) {
                            if (D < 2) {
                                bc_print_str("*");  /* Line 450 */
                            }
                            bc_print_str("*");  /* Line 460 */
                        }
                        bc_print_str("*");  /* Line 470 */
                    }
                    bc_print_str("*");  /* Line 480 */
                }
                bc_print_str("*");  /* Line 490 */
            }
            bc_print_str("*");  /* Line 500 */
        }
        bc_print_str("*");  /* Line 510 - always at least one star */
        bc_print_ln();
    }

    /* Lines 550-560: Out of guesses */
    bc_print_ln();
    bc_print_str("SORRY, THAT'S");
    bc_print_num_semi(M);
    bc_print_str("GUESSES. THE NUMBER WAS");
    bc_print_num_ln(X);
    goto line_280;

line_600:
    /* Lines 600-640: Winner! */
    bc_print_ln();
    for (N = 1; N <= 79; N++) {
        bc_print_str("*");
    }
    bc_print_ln();
    bc_print_ln();
    bc_print_str("YOU GOT IT IN");
    bc_print_num_semi(K);
    bc_print_str_ln("GUESSES!!!  LET'S PLAY AGAIN...");
    goto line_280;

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
