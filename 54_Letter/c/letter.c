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
    int L, G, A, N;
    char a_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(33); bc_print_str_ln("LETTER");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 100-230: Instructions */
    bc_print_str_ln("LETTER GUESSING GAME");
    bc_print_ln();
    bc_print_str_ln("I'LL THINK OF A LETTER OF THE ALPHABET, A TO Z.");
    bc_print_str_ln("TRY TO GUESS MY LETTER AND I'LL GIVE YOU CLUES");
    bc_print_str_ln("AS TO HOW CLOSE YOU'RE GETTING TO MY LETTER.");

line_310:
    /* Line 310: Pick letter */
    L = 65 + bc_int(bc_rnd() * 26);
    G = 0;

    /* Line 340 */
    bc_print_ln();
    bc_print_str_ln("O.K., I HAVE A LETTER.  START GUESSING.");

line_410:
    /* Lines 410-430: Get guess */
    bc_print_ln();
    bc_print_str("WHAT IS YOUR GUESS");
    G = G + 1;
    strcpy(a_str, bc_input_str_default());
    A = bc_asc(a_str);
    bc_print_ln();

    /* Lines 440-480: Check guess */
    if (A == L) goto line_500;
    if (A > L) {
        bc_print_str_ln("TOO HIGH.  TRY A LOWER LETTER.");
    } else {
        bc_print_str_ln("TOO LOW.  TRY A HIGHER LETTER.");
    }
    goto line_410;

line_500:
    /* Lines 500-515: Winner */
    bc_print_ln();
    bc_print_str("YOU GOT IT IN");
    bc_print_num_semi(G);
    bc_print_str_ln("GUESSES!!");

    if (G > 5) {
        bc_print_str_ln("BUT IT SHOULDN'T TAKE MORE THAN 5 GUESSES!");
    } else {
        bc_print_str_ln("GOOD JOB !!!!!");
        /* Line 510: Print bell characters - skip in C port */
        for (N = 1; N <= 15; N++) {
            bc_print_str(bc_chr(7));
        }
    }

    bc_print_ln();
    bc_print_str_ln("LET'S PLAY AGAIN.....");
    goto line_310;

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
