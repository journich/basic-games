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

static int R[5], S[8][8];
static int G, Q, X, Y, U, V, A, B, C;
static int E, H, A1, B1, L, M, Z_val, T_val;

/* Forward declarations */
static void gosub_650(void);
static void gosub_910(void);
static void gosub_1370(void);
static void print_board(void);

static void run_game(void) {
    int J, data_idx;
    int data[] = {1, 0, 1, 0, 0, 0, -1, 0, 0, 1, 0, 0, 0, -1, 0, -1, 15};

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 5-65: Title and instructions */
    bc_tab(32); bc_print_str_ln("CHECKERS");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    bc_print_str_ln("THIS IS THE GAME OF CHECKERS.  THE COMPUTER IS X,");
    bc_print_str_ln("AND YOU ARE O.  THE COMPUTER WILL MOVE FIRST.");
    bc_print_str_ln("SQUARES ARE REFERRED TO BY A COORDINATE SYSTEM.");
    bc_print_str_ln("(0,0) IS THE LOWER LEFT CORNER");
    bc_print_str_ln("(0,7) IS THE UPPER LEFT CORNER");
    bc_print_str_ln("(7,0) IS THE LOWER RIGHT CORNER");
    bc_print_str_ln("(7,7) IS THE UPPER RIGHT CORNER");
    bc_print_str_ln("THE COMPUTER WILL TYPE '+TO' WHEN YOU HAVE ANOTHER");
    bc_print_str_ln("JUMP.  TYPE TWO NEGATIVE NUMBERS IF YOU CANNOT JUMP.");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 80: Initialize */
    G = -1;
    R[0] = -99;

    /* Lines 120-200: Initialize board from DATA */
    data_idx = 0;
    for (X = 0; X <= 7; X++) {
        for (Y = 0; Y <= 7; Y++) {
            J = data[data_idx];
            if (J == 15) {
                data_idx = 0;
                S[X][Y] = data[data_idx];
            } else {
                S[X][Y] = J;
            }
            data_idx++;
            if (data_idx >= 17) data_idx = 0;
        }
    }

line_230:
    /* Lines 230-350: Evaluate all possible computer moves */
    for (X = 0; X <= 7; X++) {
        for (Y = 0; Y <= 7; Y++) {
            if (S[X][Y] > -1) continue;

            if (S[X][Y] == -1) {
                for (A = -1; A <= 1; A += 2) {
                    B = G;
                    gosub_650();
                }
            }
            if (S[X][Y] == -2) {
                for (A = -1; A <= 1; A += 2) {
                    for (B = -1; B <= 1; B += 2) {
                        gosub_650();
                    }
                }
            }
        }
    }

    /* Line 1140 */
    if (R[0] == -99) goto line_1880;

    /* Line 1230: Print computer's move */
    bc_print_str("FROM");
    bc_print_num_semi(R[1]);
    bc_print_num_semi(R[2]);
    bc_print_str("TO");
    bc_print_num_semi(R[3]);
    bc_print_num_semi(R[4]);
    R[0] = -99;

    /* Lines 1240-1250 */
    if (R[4] == 0) {
        S[R[3]][R[4]] = -2;
        goto line_1420;
    }
    S[R[3]][R[4]] = S[R[1]][R[2]];

    /* Lines 1310-1360: Handle jumps */
    S[R[1]][R[2]] = 0;
    if (bc_abs(R[1] - R[3]) != 2) goto line_1420;

    S[(R[1] + R[3]) / 2][(R[2] + R[4]) / 2] = 0;
    X = R[3];
    Y = R[4];

    if (S[X][Y] == -1) {
        B = -2;
        for (A = -2; A <= 2; A += 4) {
            gosub_1370();
        }
    }
    if (S[X][Y] == -2) {
        for (A = -2; A <= 2; A += 4) {
            for (B = -2; B <= 2; B += 4) {
                gosub_1370();
            }
        }
    }

    if (R[0] != -99) {
        bc_print_str("TO");
        bc_print_num_semi(R[3]);
        bc_print_num_semi(R[4]);
        R[0] = -99;
        /* Repeat move execution */
        if (R[4] == 0) {
            S[R[3]][R[4]] = -2;
        } else {
            S[R[3]][R[4]] = S[X][Y];
        }
        S[X][Y] = 0;
        if (bc_abs(X - R[3]) == 2) {
            S[(X + R[3]) / 2][(Y + R[4]) / 2] = 0;
        }
    }

line_1420:
    /* Print the board */
    print_board();

    /* Lines 1552-1570: Check for win/lose */
    Z_val = 0;
    T_val = 0;
    for (L = 0; L <= 7; L++) {
        for (M = 0; M <= 7; M++) {
            if (S[L][M] == 1 || S[L][M] == 2) Z_val = 1;
            if (S[L][M] == -1 || S[L][M] == -2) T_val = 1;
        }
    }

    if (Z_val != 1) goto line_1885;
    if (T_val != 1) goto line_1880;

line_1590:
    /* Get player's move */
    bc_print_str("FROM? ");
    E = (int)bc_input_num_default();
    H = (int)bc_input_num_default();
    X = E;
    Y = H;
    if (S[X][Y] <= 0) goto line_1590;

line_1670:
    bc_print_str("TO? ");
    A = (int)bc_input_num_default();
    B = (int)bc_input_num_default();
    X = A;
    Y = B;

    if (S[X][Y] == 0 && bc_abs(A - E) <= 2 && bc_abs(A - E) == bc_abs(B - H)) {
        goto line_1700;
    }
    goto line_1670;

line_1700:
    /* Execute player's move */
    S[A][B] = S[E][H];
    S[E][H] = 0;

    if (bc_abs(E - A) != 2) goto line_1810;

    /* Jump - remove captured piece */
    S[(E + A) / 2][(H + B) / 2] = 0;

line_1802:
    bc_print_str("+TO? ");
    A1 = (int)bc_input_num_default();
    B1 = (int)bc_input_num_default();
    if (A1 < 0) goto line_1810;

    if (S[A1][B1] != 0 || bc_abs(A1 - A) != 2 || bc_abs(B1 - B) != 2) goto line_1802;

    E = A;
    H = B;
    A = A1;
    B = B1;
    S[A][B] = S[E][H];
    S[E][H] = 0;
    S[(E + A) / 2][(H + B) / 2] = 0;
    goto line_1802;

line_1810:
    if (B == 7) S[A][B] = 2;
    goto line_230;

line_1880:
    bc_print_ln();
    bc_print_str_ln("YOU WIN.");
    basic_compat_cleanup();
    return;

line_1885:
    bc_print_ln();
    bc_print_str_ln("I WIN.");
    basic_compat_cleanup();
}

static void gosub_650(void) {
    U = X + A;
    V = Y + B;
    if (U < 0 || U > 7 || V < 0 || V > 7) return;

    if (S[U][V] == 0) {
        gosub_910();
        return;
    }
    if (S[U][V] < 0) return;

    /* Check for jump */
    U = U + A;
    V = V + B;
    if (U < 0 || V < 0 || U > 7 || V > 7) return;
    if (S[U][V] == 0) gosub_910();
}

static void gosub_910(void) {
    /* Evaluate move quality */
    if (V == 0 && S[X][Y] == -1) Q = Q + 2;
    if (bc_abs(Y - V) == 2) Q = Q + 5;
    if (Y == 7) Q = Q - 2;
    if (U == 0 || U == 7) Q = Q + 1;

    for (C = -1; C <= 1; C += 2) {
        if (U + C < 0 || U + C > 7 || V + G < 0) continue;
        if (S[U + C][V + G] < 0) {
            Q = Q + 1;
            continue;
        }
        if (U - C < 0 || U - C > 7 || V - G > 7) continue;
        if (S[U + C][V + G] > 0 && (S[U - C][V - G] == 0 || (U - C == X && V - G == Y))) {
            Q = Q - 2;
        }
    }

    if (Q > R[0]) {
        R[0] = Q;
        R[1] = X;
        R[2] = Y;
        R[3] = U;
        R[4] = V;
    }
    Q = 0;
}

static void gosub_1370(void) {
    U = X + A;
    V = Y + B;
    if (U < 0 || U > 7 || V < 0 || V > 7) return;
    if (S[U][V] == 0 && S[X + A / 2][Y + B / 2] > 0) {
        gosub_910();
    }
}

static void print_board(void) {
    int I;
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    for (Y = 7; Y >= 0; Y--) {
        for (X = 0; X <= 7; X++) {
            I = 5 * X;
            bc_tab(I);
            if (S[X][Y] == 0) bc_print_str(".");
            else if (S[X][Y] == 1) bc_print_str("O");
            else if (S[X][Y] == -1) bc_print_str("X");
            else if (S[X][Y] == -2) bc_print_str("X*");
            else if (S[X][Y] == 2) bc_print_str("O*");
        }
        bc_print_str_ln(" ");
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
