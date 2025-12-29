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

/* Array for the 10 positions (1-indexed, so size 11) */
static char a[11];  /* 'X' or 'O' */
static double q;    /* Random value used in calculations */
static int m;       /* Last entered number */
static int c;       /* Guess counter */

static void print_instructions(void) {
    /* Lines 20-140 */
    bc_print_str_ln("THE OBJECT OF THIS PUZZLE IS TO CHANGE THIS:");
    bc_print_ln();
    bc_print_str_ln("X X X X X X X X X X");
    bc_print_ln();
    bc_print_str_ln("TO THIS:");
    bc_print_ln();
    bc_print_str_ln("O O O O O O O O O O");
    bc_print_ln();
    bc_print_str_ln("BY TYPING THE NUMBER CORRESPONDING TO THE POSITION OF THE");
    bc_print_str_ln("LETTER ON SOME NUMBERS, ONE POSITION WILL CHANGE, ON");
    bc_print_str_ln("OTHERS, TWO WILL CHANGE.  TO RESET LINE TO ALL X'S, TYPE 0");
    bc_print_str_ln("(ZERO) AND TO START OVER IN THE MIDDLE OF A GAME, TYPE ");
    bc_print_str_ln("11 (ELEVEN).");
    bc_print_ln();
}

static void print_board(void) {
    /* Lines 610-640 */
    bc_print_str_ln("1 2 3 4 5 6 7 8 9 10");
    for (int z = 1; z <= 10; z++) {
        char str[2] = {a[z], '\0'};
        bc_print_str(str);
        bc_print_str(" ");
    }
    bc_print_ln();
}

static void init_board(void) {
    /* Lines 220-250: Reset board and counter */
    c = 0;
    bc_print_str_ln("1 2 3 4 5 6 7 8 9 10");
    bc_print_str_ln("X X X X X X X X X X");
    bc_print_ln();

    /* Lines 270-290: Initialize array */
    for (int x = 1; x <= 10; x++) {
        a[x] = 'X';
    }
}

static int check_win(void) {
    /* Lines 650-670: Check if all O's */
    for (int z = 1; z <= 10; z++) {
        if (a[z] != 'O') {
            return 0;
        }
    }
    return 1;
}

static void run_game(void) {
    double n_val;
    int n;
    double r;
    const char *x_str;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-6: Title */
    bc_tab(32);
    bc_print_str_ln("FLIPFLOP");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();

    print_instructions();

line_180:
    /* Line 190: Initialize random value */
    q = bc_rnd();

    /* Line 200 */
    bc_print_str_ln("HERE IS THE STARTING LINE OF X'S.");
    bc_print_ln();

    /* Lines 220-290: Initialize board */
    init_board();
    m = 0;  /* Reset last entered number */

line_320:
    /* Lines 320-330 */
    bc_print_str("INPUT THE NUMBER");
    n_val = bc_input_num_default();
    n = (int)n_val;

    /* Line 340: Check if integer */
    if (n_val != (double)n) goto line_310;

    /* Line 350: 11 = start over */
    if (n == 11) goto line_180;

    /* Line 360: > 11 is illegal */
    if (n > 11) goto line_310;

    /* Line 370: 0 = reset board */
    if (n == 0) {
        /* Lines 230-290: Reset */
        c = 0;
        bc_print_str_ln("1 2 3 4 5 6 7 8 9 10");
        bc_print_str_ln("X X X X X X X X X X");
        bc_print_ln();
        for (int x = 1; x <= 10; x++) {
            a[x] = 'X';
        }
        goto line_320;
    }

    /* Line 380: Check if same as last entry */
    if (m == n) goto line_510;

    /* Line 390: Save current entry */
    m = n;

    /* Lines 400-500: M != N case */
    if (a[n] == 'O') goto line_480;

    /* Line 410 */
    a[n] = 'O';

line_420:
    /* Line 420: Calculate secondary position */
    r = bc_tan(q + (double)n / q - (double)n) - bc_sin(q / (double)n) + 336.0 * bc_sin(8.0 * (double)n);

    /* Lines 430-440 */
    n = bc_int((r - bc_int(r)) * 10.0);
    if (n == 0) n = 10;  /* Handle edge case - BASIC arrays typically 1-10 */

    /* Lines 450-470 */
    if (a[n] == 'O') goto line_480;
    a[n] = 'O';
    goto line_610;

line_480:
    /* Lines 480-500 */
    a[n] = 'X';
    if (m == n) goto line_420;
    goto line_610;

line_510:
    /* Lines 510-600: M == N case */
    if (a[n] == 'O') goto line_590;

    /* Line 520 */
    a[n] = 'O';

line_530:
    /* Line 530: Different calculation for repeated number */
    r = 0.592 * (1.0 / bc_tan(q / (double)n + q)) / bc_sin((double)n * 2.0 + q) - bc_cos((double)n);

    /* Lines 540-550 */
    n = bc_int((r - bc_int(r)) * 10.0);
    if (n == 0) n = 10;  /* Handle edge case */

    /* Lines 560-580 */
    if (a[n] == 'O') goto line_590;
    a[n] = 'O';
    goto line_610;

line_590:
    /* Lines 590-600 */
    a[n] = 'X';
    if (m == n) goto line_530;
    goto line_610;

line_610:
    /* Lines 610-640: Print board and increment counter */
    print_board();
    c = c + 1;

    /* Lines 650-670: Check for win */
    if (!check_win()) goto line_320;

    /* Lines 680-710: Win message */
    if (c > 12) {
        bc_print_str("TRY HARDER NEXT TIME.  IT TOOK YOU");
        bc_print_num_semi(c);
        bc_print_str_ln("GUESSES.");
    } else {
        bc_print_str("VERY GOOD.  YOU GUESSED IT IN ONLY");
        bc_print_num_semi(c);
        bc_print_str_ln("GUESSES.");
    }

    /* Lines 720-740: Play again? */
    bc_print_str("DO YOU WANT TO TRY ANOTHER PUZZLE");
    x_str = bc_input_str_default();
    if (x_str[0] == 'N' || x_str[0] == 'n') {
        goto line_780;
    }

    /* Lines 760-770 */
    bc_print_ln();
    goto line_180;

line_780:
    basic_compat_cleanup();
    return;

line_310:
    /* Line 310 */
    bc_print_str_ln("ILLEGAL ENTRY--TRY AGAIN.");
    goto line_320;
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
