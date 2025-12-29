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

static int A1[4];  /* Input digits as ASCII codes (1-indexed) */
static int A[4];   /* Secret number digits (1-indexed) */
static int B[4];   /* Guess digits (1-indexed) */
static int Y;      /* Win counter */

static void run_game(void) {
    int I, J, Z, C, D, T;
    char a_str[256];
    const char *input;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 5-10: Title */
    bc_tab(33); bc_print_str_ln("BAGELS");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();

    /* Line 40: Initialize */
    Y = 0;
    T = 255;

    /* Lines 50: Blank lines */
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

line_70:
    /* Line 70: Ask for rules */
    input = bc_input_str("WOULD YOU LIKE THE RULES (YES OR NO)");
    strcpy(a_str, input);

    /* Line 90: Check if NO */
    if (bc_left(a_str, 1)[0] != 'N') {
        /* Lines 100-140: Print rules */
        bc_print_ln();
        bc_print_str_ln("I AM THINKING OF A THREE-DIGIT NUMBER.  TRY TO GUESS");
        bc_print_str_ln("MY NUMBER AND I WILL GIVE YOU CLUES AS FOLLOWS:");
        bc_print_str_ln("   PICO   - ONE DIGIT CORRECT BUT IN THE WRONG POSITION");
        bc_print_str_ln("   FERMI  - ONE DIGIT CORRECT AND IN THE RIGHT POSITION");
        bc_print_str_ln("   BAGELS - NO DIGITS CORRECT");
    }

line_150:
    /* Lines 150-200: Generate secret number with unique digits */
    for (I = 1; I <= 3; I++) {
line_160:
        A[I] = bc_int(10 * bc_rnd());
        /* Line 165 */
        if (I - 1 == 0) goto line_200;
        /* Lines 170-190 */
        for (J = 1; J <= I - 1; J++) {
            if (A[I] == A[J]) goto line_160;
        }
line_200:
        ;
    }

    /* Line 210 */
    bc_print_ln();
    bc_print_str_ln("O.K.  I HAVE A NUMBER IN MIND.");

    /* Line 220: Main guessing loop - 20 guesses */
    for (I = 1; I <= 20; I++) {
line_230:
        /* Line 230 */
        bc_print_str("GUESS #");
        bc_print_num_comma(I);

        /* Line 240: Get input */
        input = bc_input_str_default();
        strcpy(a_str, input);

        /* Line 245: Check length */
        if (bc_len(a_str) != 3) {
            bc_print_str_ln("TRY GUESSING A THREE-DIGIT NUMBER.");
            goto line_230;
        }

        /* Line 250: Convert to digit values */
        for (Z = 1; Z <= 3; Z++) {
            A1[Z] = bc_asc(bc_mid(a_str, Z, 1));
        }

        /* Lines 260-290: Validate digits */
        for (J = 1; J <= 3; J++) {
            if (A1[J] < 48) {
                bc_print_str_ln("WHAT?");
                goto line_230;
            }
            if (A1[J] > 57) {
                bc_print_str_ln("WHAT?");
                goto line_230;
            }
            B[J] = A1[J] - 48;
        }

        /* Lines 320-340: Check for duplicate digits in guess */
        if (B[1] == B[2]) {
            bc_print_str_ln("OH, I FORGOT TO TELL YOU THAT THE NUMBER I HAVE IN MIND");
            bc_print_str_ln("HAS NO TWO DIGITS THE SAME.");
            goto line_230;
        }
        if (B[2] == B[3]) {
            bc_print_str_ln("OH, I FORGOT TO TELL YOU THAT THE NUMBER I HAVE IN MIND");
            bc_print_str_ln("HAS NO TWO DIGITS THE SAME.");
            goto line_230;
        }
        if (B[3] == B[1]) {
            bc_print_str_ln("OH, I FORGOT TO TELL YOU THAT THE NUMBER I HAVE IN MIND");
            bc_print_str_ln("HAS NO TWO DIGITS THE SAME.");
            goto line_230;
        }

        /* Lines 350: Initialize counters */
        C = 0;  /* PICO count */
        D = 0;  /* FERMI count */

        /* Lines 360-450: Check for PICOs (wrong position) */
        for (J = 1; J <= 2; J++) {
            if (A[J] == B[J + 1]) C = C + 1;
            if (A[J + 1] == B[J]) C = C + 1;
        }
        if (A[1] == B[3]) C = C + 1;
        if (A[3] == B[1]) C = C + 1;

        /* Lines 460-490: Check for FERMIs (correct position) */
        for (J = 1; J <= 3; J++) {
            if (A[J] == B[J]) D = D + 1;
        }

        /* Line 500: Check for win */
        if (D == 3) {
            bc_print_str_ln("YOU GOT IT!!!");
            bc_print_ln();
            Y = Y + 1;
            goto line_700;
        }

        /* Lines 505-540: Print PICOs */
        if (C != 0) {
            for (J = 1; J <= C; J++) {
                bc_print_str("PICO ");
            }
        }

        /* Lines 545-570: Print FERMIs */
        if (D != 0) {
            for (J = 1; J <= D; J++) {
                bc_print_str("FERMI ");
            }
        }

        /* Lines 580-590: Print BAGELS if no matches */
        if (C + D == 0) {
            bc_print_str("BAGELS");
        }

        /* Line 600 */
        bc_print_ln();
    }

    /* Lines 610-615: Out of guesses */
    bc_print_str_ln("OH WELL.");
    bc_print_str("THAT'S TWENTY GUESSES.  MY NUMBER WAS");
    bc_print_num_ln(100 * A[1] + 10 * A[2] + A[3]);

line_700:
    /* Line 700: Play again? */
    input = bc_input_str("PLAY AGAIN (YES OR NO)");
    strcpy(a_str, input);

    /* Line 720 */
    if (bc_left(a_str, 1)[0] == 'Y') goto line_150;

    /* Lines 730-740: Print score if any wins */
    if (Y != 0) {
        bc_print_ln();
        bc_print_str("A");
        bc_print_num_semi(Y);
        bc_print_str_ln("POINT BAGELS BUFF!!");
    }

    /* Line 750 */
    bc_print_str_ln("HOPE YOU HAD FUN.  BYE.");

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
