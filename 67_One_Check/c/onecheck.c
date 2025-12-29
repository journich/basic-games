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

static int A[65];

static void run_game(void) {
    int J, I, M, F, T, F1, F2, T1, T2, S;
    char a_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-6: Title */
    bc_tab(30); bc_print_str_ln("ONE CHECK");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 10-66: Instructions */
    bc_print_str_ln("SOLITAIRE CHECKER PUZZLE BY DAVID AHL");
    bc_print_ln();
    bc_print_str_ln("48 CHECKERS ARE PLACED ON THE 2 OUTSIDE SPACES OF A");
    bc_print_str_ln("STANDARD 64-SQUARE CHECKERBOARD.  THE OBJECT IS TO");
    bc_print_str_ln("REMOVE AS MANY CHECKERS AS POSSIBLE BY DIAGONAL JUMPS");
    bc_print_str_ln("(AS IN STANDARD CHECKERS).  USE THE NUMBERED BOARD TO");
    bc_print_str_ln("INDICATE THE SQUARE YOU WISH TO JUMP FROM AND TO.  ON");
    bc_print_str_ln("THE BOARD PRINTED OUT ON EACH TURN '1' INDICATES A");
    bc_print_str_ln("CHECKER AND '0' AN EMPTY SQUARE.  WHEN YOU HAVE NO");
    bc_print_str_ln("POSSIBLE JUMPS REMAINING, INPUT A '0' IN RESPONSE TO");
    bc_print_str_ln("QUESTION 'JUMP FROM ?'");
    bc_print_ln();
    bc_print_str_ln("HERE IS THE NUMERICAL BOARD:");
    bc_print_ln();

    /* Print numbered board */
    for (J = 1; J <= 57; J += 8) {
        bc_print_num_semi(J);
        bc_tab(4);
        bc_print_num_semi(J + 1);
        bc_tab(8);
        bc_print_num_semi(J + 2);
        bc_tab(12);
        bc_print_num_semi(J + 3);
        bc_tab(16);
        bc_print_num_semi(J + 4);
        bc_tab(20);
        bc_print_num_semi(J + 5);
        bc_tab(24);
        bc_print_num_semi(J + 6);
        bc_tab(28);
        bc_print_num_ln(J + 7);
    }
    bc_print_ln();
    bc_print_str_ln("AND HERE IS THE OPENING POSITION OF THE CHECKERS.");
    bc_print_ln();

line_70:
    /* Initialize board */
    for (J = 1; J <= 64; J++) {
        A[J] = 1;
    }
    /* Clear middle squares */
    for (J = 19; J <= 43; J += 8) {
        for (I = J; I <= J + 3; I++) {
            A[I] = 0;
        }
    }
    M = 0;

line_340:
    /* Print board */
    for (J = 1; J <= 57; J += 8) {
        for (I = J; I <= J + 7; I++) {
            bc_print_num_semi(A[I]);
        }
        bc_print_ln();
    }
    bc_print_ln();

line_100:
    bc_print_str("JUMP FROM");
    F = (int)bc_input_num_default();
    if (F == 0) goto line_500;
    bc_print_str("TO");
    T = (int)bc_input_num_default();
    bc_print_ln();

    /* Check legality of move */
    F1 = (F - 1) / 8;
    F2 = F - 8 * F1;
    T1 = (T - 1) / 8;
    T2 = T - 8 * T1;

    if (F1 > 7) goto line_230;
    if (T1 > 7) goto line_230;
    if (F2 > 8) goto line_230;
    if (T2 > 8) goto line_230;
    if (bc_abs(F1 - T1) != 2) goto line_230;
    if (bc_abs(F2 - T2) != 2) goto line_230;
    if (A[(T + F) / 2] == 0) goto line_230;
    if (A[F] == 0) goto line_230;
    if (A[T] == 1) goto line_230;
    goto line_250;

line_230:
    bc_print_str_ln("ILLEGAL MOVE.  TRY AGAIN...");
    goto line_100;

line_250:
    /* Update board */
    A[T] = 1;
    A[F] = 0;
    A[(T + F) / 2] = 0;
    M = M + 1;
    goto line_340;

line_500:
    /* End game summary */
    S = 0;
    for (I = 1; I <= 64; I++) {
        S = S + A[I];
    }

    bc_print_ln();
    bc_print_str("YOU MADE");
    bc_print_num_semi(M);
    bc_print_str("JUMPS AND HAD");
    bc_print_num_semi(S);
    bc_print_str_ln("PIECES");
    bc_print_str_ln("REMAINING ON THE BOARD.");
    bc_print_ln();

line_562:
    bc_print_str("TRY AGAIN");
    strcpy(a_str, bc_input_str_default());
    if (strcmp(a_str, "YES") == 0) goto line_70;
    if (strcmp(a_str, "NO") == 0) goto line_600;
    bc_print_str_ln("PLEASE ANSWER 'YES' OR 'NO'.");
    goto line_562;

line_600:
    bc_print_ln();
    bc_print_str_ln("O.K.  HOPE YOU HAD FUN!!");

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
