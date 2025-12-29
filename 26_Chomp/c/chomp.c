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

static int A[11][11];
static int R, C, P, P1, I1, R1, C1, F;
static int I, J;

/* Forward declaration */
static void print_board(void);

static void run_game(void) {
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(33); bc_print_str_ln("CHOMP");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 110-150: Instructions prompt */
    bc_print_ln();
    bc_print_str_ln("THIS IS THE GAME OF CHOMP (SCIENTIFIC AMERICAN, JAN 1973)");
    bc_print_str("DO YOU WANT THE RULES (1=YES, 0=NO!)? ");
    R = (int)bc_input_num_default();
    if (R == 0) goto line_340;

    /* Lines 160-330: Print instructions with sample board */
    F = 1;
    R = 5;
    C = 7;
    bc_print_str_ln("CHOMP IS FOR 1 OR MORE PLAYERS (HUMANS ONLY).");
    bc_print_ln();
    bc_print_str_ln("HERE'S HOW A BOARD LOOKS (THIS ONE IS 5 BY 7):");

    /* Initialize sample board */
    for (I = 1; I <= R; I++) {
        for (J = 1; J <= C; J++) {
            A[I][J] = 1;
        }
    }
    A[1][1] = -1;
    print_board();

    bc_print_ln();
    bc_print_str_ln("THE BOARD IS A BIG COOKIE - R ROWS HIGH AND C COLUMNS");
    bc_print_str_ln("WIDE. YOU INPUT R AND C AT THE START. IN THE UPPER LEFT");
    bc_print_str_ln("CORNER OF THE COOKIE IS A POISON SQUARE (P). THE ONE WHO");
    bc_print_str_ln("CHOMPS THE POISON SQUARE LOSES. TO TAKE A CHOMP, TYPE THE");
    bc_print_str_ln("ROW AND COLUMN OF ONE OF THE SQUARES ON THE COOKIE.");
    bc_print_str_ln("ALL OF THE SQUARES BELOW AND TO THE RIGHT OF THAT SQUARE");
    bc_print_str_ln("(INCLUDING THAT SQUARE, TOO) DISAPPEAR -- CHOMP!!");
    bc_print_str_ln("NO FAIR CHOMPING SQUARES THAT HAVE ALREADY BEEN CHOMPED,");
    bc_print_str_ln("OR THAT ARE OUTSIDE THE ORIGINAL DIMENSIONS OF THE COOKIE.");
    bc_print_ln();

line_340:
    bc_print_str_ln("HERE WE GO...");

    /* Lines 360-379: Initialize board */
    F = 0;
    for (I = 1; I <= 10; I++) {
        for (J = 1; J <= 10; J++) {
            A[I][J] = 0;
        }
    }

    /* Lines 380-410 */
    bc_print_ln();
    bc_print_str("HOW MANY PLAYERS? ");
    P = (int)bc_input_num_default();
    I1 = 0;

line_420:
    bc_print_str("HOW MANY ROWS? ");
    R = (int)bc_input_num_default();
    if (R > 9) {
        bc_print_str("TOO MANY ROWS (9 IS MAXIMUM). NOW, ");
        goto line_420;
    }

line_470:
    bc_print_str("HOW MANY COLUMNS? ");
    C = (int)bc_input_num_default();
    if (C > 9) {
        bc_print_str("TOO MANY COLUMNS (9 IS MAXIMUM). NOW, ");
        goto line_470;
    }

    bc_print_ln();

    /* Lines 540-590: Initialize game board */
    for (I = 1; I <= R; I++) {
        for (J = 1; J <= C; J++) {
            A[I][J] = 1;
        }
    }
    A[1][1] = -1;

line_610:
    /* Print the board */
    print_board();

line_820:
    /* Lines 780-820: Get player turn */
    I1 = I1 + 1;
    P1 = I1 - bc_int(I1 / P) * P;
    if (P1 == 0) P1 = P;

    bc_print_str("PLAYER");
    bc_print_num_ln(P1);
    bc_print_str("COORDINATES OF CHOMP (ROW,COLUMN)? ");
    R1 = (int)bc_input_num_default();
    C1 = (int)bc_input_num_default();

    /* Lines 850-890: Validate move */
    if (R1 < 1 || R1 > R || C1 < 1 || C1 > C) goto line_920;
    if (A[R1][C1] == 0) goto line_920;
    if (A[R1][C1] == -1) goto line_1010;
    goto line_940;

line_920:
    bc_print_str_ln("NO FAIR. YOU'RE TRYING TO CHOMP ON EMPTY SPACE!");
    goto line_820;

line_940:
    /* Lines 940-980: Remove squares */
    for (I = R1; I <= R; I++) {
        for (J = C1; J <= C; J++) {
            A[I][J] = 0;
        }
    }
    goto line_610;

line_1010:
    /* Lines 1010-1060: Game over */
    bc_print_str("YOU LOSE, PLAYER");
    bc_print_num_ln(P1);
    bc_print_ln();
    bc_print_str("AGAIN (1=YES, 0=NO!)? ");
    R = (int)bc_input_num_default();
    if (R == 1) goto line_340;

    basic_compat_cleanup();
}

static void print_board(void) {
    bc_print_ln();
    bc_tab(7);
    bc_print_str_ln("1 2 3 4 5 6 7 8 9");

    for (I = 1; I <= R; I++) {
        bc_print_num_semi(I);
        bc_tab(7);
        for (J = 1; J <= C; J++) {
            if (A[I][J] == -1) {
                bc_print_str("P ");
            } else if (A[I][J] == 0) {
                /* Already chomped - skip */
            } else {
                bc_print_str("* ");
            }
        }
        bc_print_ln();
    }
    bc_print_ln();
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
