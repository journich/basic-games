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
    char a_str[256], d_str[256];
    char b_str[41][2];  /* B$(40) */
    char t_str[2];
    int L, I, J;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 1-3: Title */
    bc_tab(34); bc_print_str_ln("NAME");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 10-20 */
    bc_print_str_ln("HELLO.");
    bc_print_str_ln("MY NAME IS CREATIVE COMPUTER.");
    bc_print_str("WHAT'S YOUR NAME (FIRST AND LAST");
    strcpy(a_str, bc_input_str_default());
    L = (int)strlen(a_str);

    /* Line 30 */
    bc_print_ln();
    bc_print_str("THANK YOU, ");

    /* Line 40: FOR I=1 TO L: B$(I)=MID$(A$,I,1): NEXT I */
    for (I = 1; I <= L; I++) {
        b_str[I][0] = a_str[I - 1];
        b_str[I][1] = '\0';
    }

    /* Line 50: FOR I=L TO 1 STEP -1: PRINT B$(I);: NEXT I */
    for (I = L; I >= 1; I--) {
        bc_print_str(b_str[I]);
    }

    /* Lines 60-70 */
    bc_print_str_ln(".");
    bc_print_str_ln("OOPS!  I GUESS I GOT IT BACKWARDS.  A SMART");
    bc_print_str_ln("COMPUTER LIKE ME SHOULDN'T MAKE A MISTAKE LIKE THAT!");
    bc_print_ln();

    /* Lines 80-90 */
    bc_print_str_ln("BUT I JUST NOTICED YOUR LETTERS ARE OUT OF ORDER.");
    bc_print_str("LET'S PUT THEM IN ORDER LIKE THIS: ");

    /* Lines 100-130: Insertion sort */
    for (J = 2; J <= L; J++) {
        I = J - 1;
        t_str[0] = b_str[J][0];
        t_str[1] = '\0';

    line_110:
        if (t_str[0] > b_str[I][0]) goto line_130;
        b_str[I + 1][0] = b_str[I][0];
        I = I - 1;
        if (I > 0) goto line_110;

    line_130:
        b_str[I + 1][0] = t_str[0];
    }

    /* Line 140: FOR I=1 TO L: PRINT B$(I);: NEXT I: PRINT: PRINT */
    for (I = 1; I <= L; I++) {
        bc_print_str(b_str[I]);
    }
    bc_print_ln();
    bc_print_ln();

    /* Lines 150-180 */
    bc_print_str("DON'T YOU LIKE THAT BETTER");
    strcpy(d_str, bc_input_str_default());

    if (strcmp(d_str, "YES") == 0) goto line_180;

    /* Line 170 */
    bc_print_ln();
    bc_print_str_ln("I'M SORRY YOU DON'T LIKE IT THAT WAY.");
    goto line_200;

line_180:
    bc_print_ln();
    bc_print_str_ln("I KNEW YOU'D AGREE!!");

line_200:
    bc_print_ln();
    bc_print_str("I REALLY ENJOYED MEETING YOU ");
    bc_print_str(a_str);
    bc_print_str_ln(".");
    bc_print_str_ln("HAVE A NICE DAY!");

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
