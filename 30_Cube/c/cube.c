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

static int A, B, C, D, E, F, G, H, I_val, J, K, L, M, N, O;
static int W, X, Y, P, Q, R;
static double A1, Z1, Z2;
static int B7, Z, S;

static void run_game(void) {
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Title */
    bc_tab(34); bc_print_str_ln("CUBE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    /* Instructions */
    bc_print_str_ln("DO YOU WANT TO SEE THE INSTRUCTIONS? (YES--1,NO--0)");
    bc_print_str("? ");
    B7 = (int)bc_input_num_default();

    if (B7 != 0) {
        bc_print_str_ln("THIS IS A GAME IN WHICH YOU WILL BE PLAYING AGAINST THE");
        bc_print_str_ln("RANDOM DECISION OF THE COMPUTER. THE FIELD OF PLAY IS A");
        bc_print_str_ln("CUBE OF SIDE 3. ANY OF THE 27 LOCATIONS CAN BE DESIGNATED");
        bc_print_str_ln("BY INPUTING THREE NUMBERS SUCH AS 2,3,1. AT THE START,");
        bc_print_str_ln("YOU ARE AUTOMATICALLY AT LOCATION 1,1,1. THE OBJECT OF");
        bc_print_str_ln("THE GAME IS TO GET TO LOCATION 3,3,3. ONE MINOR DETAIL:");
        bc_print_str_ln("THE COMPUTER WILL PICK, AT RANDOM, 5 LOCATIONS AT WHICH");
        bc_print_str_ln("IT WILL PLANT LAND MINES. IF YOU HIT ONE OF THESE LOCATIONS");
        bc_print_str_ln("YOU LOSE. ONE OTHER DETAIL: YOU MAY MOVE ONLY ONE SPACE ");
        bc_print_str_ln("IN ONE DIRECTION EACH MOVE. FOR  EXAMPLE: FROM 1,1,2 YOU");
        bc_print_str_ln("MAY MOVE TO 2,1,2 OR 1,1,3. YOU MAY NOT CHANGE");
        bc_print_str_ln("TWO OF THE NUMBERS ON THE SAME MOVE. IF YOU MAKE AN ILLEGAL");
        bc_print_str_ln("MOVE, YOU LOSE AND THE COMPUTER TAKES THE MONEY YOU MAY");
        bc_print_str_ln("HAVE BET ON THAT ROUND.");
        bc_print_ln();
        bc_print_ln();
        bc_print_str_ln("ALL YES OR NO QUESTIONS WILL BE ANSWERED BY A 1 FOR YES");
        bc_print_str_ln("OR A 0 (ZERO) FOR NO.");
        bc_print_ln();
        bc_print_str_ln("WHEN STATING THE AMOUNT OF A WAGER, PRINT ONLY THE NUMBER");
        bc_print_str_ln("OF DOLLARS (EXAMPLE: 250)  YOU ARE AUTOMATICALLY STARTED WITH");
        bc_print_str_ln("500 DOLLARS IN YOUR ACCOUNT.");
        bc_print_ln();
        bc_print_str_ln("GOOD LUCK!");
    }

    A1 = 500;

line_380:
    /* Generate mine locations */
    A = bc_int(3 * bc_rnd()); if (A == 0) A = 3;
    B = bc_int(3 * bc_rnd()); if (B == 0) B = 2;
    C = bc_int(3 * bc_rnd()); if (C == 0) C = 3;
    D = bc_int(3 * bc_rnd()); if (D == 0) D = 1;
    E = bc_int(3 * bc_rnd()); if (E == 0) E = 3;
    F = bc_int(3 * bc_rnd()); if (F == 0) F = 3;
    G = bc_int(3 * bc_rnd()); if (G == 0) G = 3;
    H = bc_int(3 * bc_rnd()); if (H == 0) H = 3;
    I_val = bc_int(3 * bc_rnd()); if (I_val == 0) I_val = 2;
    J = bc_int(3 * bc_rnd()); if (J == 0) J = 3;
    K = bc_int(3 * bc_rnd()); if (K == 0) K = 2;
    L = bc_int(3 * bc_rnd()); if (L == 0) L = 3;
    M = bc_int(3 * bc_rnd()); if (M == 0) M = 3;
    N = bc_int(3 * bc_rnd()); if (N == 0) N = 1;
    O = bc_int(3 * bc_rnd()); if (O == 0) O = 3;

    bc_print_str("WANT TO MAKE A WAGER? ");
    Z = (int)bc_input_num_default();

    if (Z != 0) {
line_870:
        bc_print_str("HOW MUCH ? ");
        Z1 = bc_input_num_default();
        if (A1 < Z1) {
            bc_print_str("TRIED TO FOOL ME; BET AGAIN ");
            goto line_870;
        }
    }

    W = 1;
    X = 1;
    Y = 1;

    bc_print_ln();

line_920:
    bc_print_str("IT'S YOUR MOVE:  ? ");
    P = (int)bc_input_num_default();
    Q = (int)bc_input_num_default();
    R = (int)bc_input_num_default();

    /* Check for illegal move */
    if (P > W + 1) goto line_1030;
    if (P == W + 1) {
        if (Q >= X + 1) goto line_1030;
    }
    if (Q > X + 1) goto line_1030;
    if (Q == X + 1) {
        if (R >= Y + 1) goto line_1030;
    }
    if (R > Y + 1) goto line_1030;
    goto line_1050;

line_1030:
    bc_print_ln();
    bc_print_str_ln("ILLEGAL MOVE. YOU LOSE.");
    goto line_1440;

line_1050:
    W = P;
    X = Q;
    Y = R;

    /* Check for win */
    if (P == 3 && Q == 3 && R == 3) goto line_1530;

    /* Check for mines */
    if (P == A && Q == B && R == C) goto line_1400;
    if (P == D && Q == E && R == F) goto line_1400;
    if (P == G && Q == H && R == I_val) goto line_1400;
    if (P == J && Q == K && R == L) goto line_1400;
    if (P == M && Q == N && R == O) goto line_1400;

    bc_print_str("NEXT MOVE: ");
    goto line_920;

line_1400:
    bc_print_str_ln("******BANG******");
    bc_print_str_ln("YOU LOSE!");
    bc_print_ln();
    bc_print_ln();

line_1440:
    if (Z == 0) goto line_1580;
    bc_print_ln();
    Z2 = A1 - Z1;
    if (Z2 > 0) {
        bc_print_str(" YOU NOW HAVE");
        bc_print_num_semi(Z2);
        bc_print_str_ln(" DOLLARS.");
        A1 = Z2;
        goto line_1580;
    }
    bc_print_str_ln("YOU BUST.");
    goto line_1610;

line_1530:
    bc_print_str_ln("CONGRATULATIONS!");
    if (Z == 0) goto line_1580;
    Z2 = A1 + Z1;
    bc_print_str("YOU NOW HAVE");
    bc_print_num_semi(Z2);
    bc_print_str_ln(" DOLLARS.");
    A1 = Z2;

line_1580:
    bc_print_str("DO YOU WANT TO TRY AGAIN ? ");
    S = (int)bc_input_num_default();
    if (S == 1) goto line_380;

line_1610:
    bc_print_str_ln("TOUGH LUCK!");
    bc_print_ln();
    bc_print_str_ln("GOODBYE.");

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
