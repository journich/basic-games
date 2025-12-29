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
    int R, T, Z, M, E, S, X, H, Q, O;
    double F;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 5-12: Title */
    bc_tab(33); bc_print_str_ln("CRAPS");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    R = 0;
    bc_print_str_ln("2,3,12 ARE LOSERS; 4,5,6,8,9,10 ARE POINTS; 7,11 ARE NATURAL WINNERS.");

line_22:
    T = 1;
    bc_print_str("PICK A NUMBER AND INPUT TO ROLL DICE");
    Z = (int)bc_input_num_default();

line_24:
    bc_rnd_arg(0);  /* RND(0) */
    T = T + 1;
    if (T <= Z) goto line_24;

line_27:
    bc_print_str("INPUT THE AMOUNT OF YOUR WAGER.");
    F = bc_input_num_default();
    bc_print_str_ln("I WILL NOW THROW THE DICE");

line_40:
    E = bc_int(7 * bc_rnd());
    S = bc_int(7 * bc_rnd());
    X = E + S;

    if (X == 7 || X == 11) {
        bc_print_num_semi(X);
        bc_print_str_ln("- NATURAL....A WINNER!!!!");
        bc_print_num_semi(X);
        bc_print_str("PAYS EVEN MONEY, YOU WIN");
        bc_print_num_semi(F);
        bc_print_str_ln("DOLLARS");
        goto line_210;
    }

    if (X == 1 || X == 0) goto line_40;

    if (X == 2) {
        bc_print_num_semi(X);
        bc_print_str_ln("- SNAKE EYES....YOU LOSE.");
        bc_print_str("YOU LOSE");
        bc_print_num_semi(F);
        bc_print_str_ln("DOLLARS.");
        F = -F;
        goto line_210;
    }

    if (X == 3 || X == 12) {
        bc_print_num_semi(X);
        bc_print_str_ln(" - CRAPS...YOU LOSE.");
        bc_print_str("YOU LOSE");
        bc_print_num_semi(F);
        bc_print_str_ln("DOLLARS.");
        F = -F;
        goto line_210;
    }

    /* Point established */
    bc_print_num_semi(X);
    bc_print_str_ln("IS THE POINT. I WILL ROLL AGAIN");

line_230:
    H = bc_int(7 * bc_rnd());
    Q = bc_int(7 * bc_rnd());
    O = H + Q;

    if (O == 1 || O == 0) goto line_230;

    if (O == 7) {
        bc_print_num_semi(O);
        bc_print_str_ln("- CRAPS. YOU LOSE.");
        bc_print_str("YOU LOSE $");
        bc_print_num_ln(F);
        F = -F;
        goto line_210;
    }

    if (O == X) {
        bc_print_num_semi(X);
        bc_print_str_ln("- A WINNER.........CONGRATS!!!!!!!!");
        bc_print_num_semi(X);
        bc_print_str("AT 2 TO 1 ODDS PAYS YOU...LET ME SEE...");
        bc_print_num_semi(2 * F);
        bc_print_str_ln("DOLLARS");
        F = 2 * F;
        goto line_210;
    }

    bc_print_num_semi(O);
    bc_print_str_ln(" - NO POINT. I WILL ROLL AGAIN");
    goto line_230;

line_210:
    R = R + (int)F;

line_320:
    bc_print_str(" IF YOU WANT TO PLAY AGAIN PRINT 5 IF NOT PRINT 2");
    M = (int)bc_input_num_default();

    if (R < 0) {
        bc_print_str("YOU ARE NOW UNDER $");
        bc_print_num_ln(-R);
    } else if (R > 0) {
        bc_print_str("YOU ARE NOW AHEAD $");
        bc_print_num_ln(R);
    } else {
        bc_print_str_ln("YOU ARE NOW EVEN AT 0");
    }

    if (M == 5) goto line_27;

    if (R < 0) {
        bc_print_str_ln("TOO BAD, YOU ARE IN THE HOLE. COME AGAIN.");
    } else if (R > 0) {
        bc_print_str_ln("CONGRATULATIONS---YOU CAME OUT A WINNER. COME AGAIN!");
    } else {
        bc_print_str_ln("CONGRATULATIONS---YOU CAME OUT EVEN, NOT BAD FOR AN AMATEUR");
    }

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
