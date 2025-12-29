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

static int N;  /* Pile size */
static int M;  /* Win option: 1=take last wins, 2=take last loses */
static int A, B;  /* Min and max objects per turn */
static int S;  /* Start option */
static int C;  /* A+B sum */
static int W;  /* Win flag */
static int Q;  /* Temp for computer strategy */
static int P;  /* Objects taken */

/* Line 600-800: Computer's move */
static void computer_move(void) {
    Q = N;
    /* Line 610-620 */
    if (M != 1) Q = Q - 1;
    /* Line 630-670: Check if computer wins immediately */
    if (M != 1) {
        if (N <= A) {
            W = 1;
            bc_print_str("COMPUTER TAKES");
            bc_print_num_semi(N);
            bc_print_str_ln("AND LOSES.");
            return;
        }
    } else {
        if (N <= B) {
            W = 1;
            bc_print_str("COMPUTER TAKES");
            bc_print_num_semi(N);
            bc_print_str_ln("AND WINS.");
            return;
        }
    }
    /* Line 720: Calculate optimal move */
    P = Q - C * bc_int(Q / C);
    /* Line 730-760: Ensure P is in valid range */
    if (P < A) P = A;
    if (P > B) P = B;
    /* Line 770-780: Make move */
    N = N - P;
    bc_print_str("COMPUTER TAKES");
    bc_print_num_semi(P);
    bc_print_str("AND LEAVES");
    bc_print_num_ln(N);
    W = 0;
}

/* Line 810-1070: Player's move */
static void player_move(void) {
    bc_print_ln();
    bc_print_str("YOUR MOVE ");

line_820:
    P = (int)bc_input_num_default();

    /* Line 830-860: Check for zero */
    if (P == 0) {
        bc_print_str_ln("I TOLD YOU NOT TO USE ZERO! COMPUTER WINS BY FORFEIT.");
        W = 1;
        return;
    }

    /* Line 870-910: Validate move */
    if (P != bc_int(P)) goto line_920;
    if (P < A) {
        if (P != N) goto line_920;
    }
    if (P <= B) goto line_940;

line_920:
    bc_print_str("ILLEGAL MOVE, REENTER IT ");
    goto line_820;

line_940:
    N = N - P;
    if (N != 0) goto line_1030;

    /* Line 960-1020: Player took last */
    if (M == 1) {
        bc_print_str_ln("CONGRATULATIONS, YOU WIN.");
        W = 1;
        return;
    } else {
        bc_print_str_ln("TOUGH LUCK, YOU LOSE.");
        W = 1;
        return;
    }

line_1030:
    if (N >= 0) {
        W = 0;
        return;
    }
    /* Line 1040-1050: Invalid move (took too many) */
    N = N + P;
    goto line_920;
}

static void run_game(void) {
    int I;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(33); bc_print_str_ln("BATNUM");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 110-190: Instructions */
    bc_print_str_ln("THIS PROGRAM IS A 'BATTLE OF NUMBERS' GAME, WHERE THE");
    bc_print_str_ln("COMPUTER IS YOUR OPPONENT.");
    bc_print_ln();
    bc_print_str_ln("THE GAME STARTS WITH AN ASSUMED PILE OF OBJECTS. YOU");
    bc_print_str_ln("AND YOUR OPPONENT ALTERNATELY REMOVE OBJECTS FROM THE PILE.");
    bc_print_str_ln("WINNING IS DEFINED IN ADVANCE AS TAKING THE LAST OBJECT OR");
    bc_print_str_ln("NOT. YOU CAN ALSO SPECIFY SOME OTHER BEGINNING CONDITIONS.");
    bc_print_str_ln("DON'T USE ZERO, HOWEVER, IN PLAYING THE GAME.");
    bc_print_str_ln("ENTER A NEGATIVE NUMBER FOR NEW PILE SIZE TO STOP PLAYING.");
    bc_print_ln();
    goto line_330;

line_220:
    for (I = 1; I <= 10; I++) {
        bc_print_ln();
    }

line_330:
    N = (int)bc_input_num("ENTER PILE SIZE");
    if (N < 1) goto line_330;
    if (N != bc_int(N)) goto line_220;
    if (N < 1) goto line_220;

line_390:
    M = (int)bc_input_num("ENTER WIN OPTION - 1 TO TAKE LAST, 2 TO AVOID LAST: ");
    if (M != 1 && M != 2) goto line_390;

line_430:
    bc_print_str("ENTER MIN AND MAX ");
    A = (int)bc_input_num_default();
    B = (int)bc_input_num_default();
    if (A > B) goto line_430;
    if (A < 1) goto line_430;
    if (A != bc_int(A)) goto line_430;
    if (B != bc_int(B)) goto line_430;

line_490:
    S = (int)bc_input_num("ENTER START OPTION - 1 COMPUTER FIRST, 2 YOU FIRST ");
    if (S != 1 && S != 2) goto line_490;

    bc_print_ln();
    bc_print_ln();

    C = A + B;
    if (S == 2) goto line_570;

line_550:
    computer_move();
    if (W == 1) goto line_220;

line_570:
    player_move();
    if (W == 1) goto line_220;
    goto line_550;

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
