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

static int fnr(void) {
    return bc_int(5 * bc_rnd() + 1);
}

static void run_game(void) {
    int P, G, R, S, T, U, V;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 1-3: Title */
    bc_tab(33); bc_print_str_ln("NUMBER");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 4-9: Instructions */
    bc_print_str_ln("YOU HAVE 100 POINTS.  BY GUESSING NUMBERS FROM 1 TO 5, YOU");
    bc_print_str_ln("CAN GAIN OR LOSE POINTS DEPENDING UPON HOW CLOSE YOU GET TO");
    bc_print_str_ln("A RANDOM NUMBER SELECTED BY THE COMPUTER.");
    bc_print_ln();
    bc_print_str_ln("YOU OCCASIONALLY WILL GET A JACKPOT WHICH WILL DOUBLE(!)");
    bc_print_str_ln("YOUR POINT COUNT.  YOU WIN WHEN YOU GET 500 POINTS.");
    bc_print_ln();

    P = 100;

line_12:
    G = (int)bc_input_num("GUESS A NUMBER FROM 1 TO 5");

    R = fnr();
    S = fnr();
    T = fnr();
    U = fnr();
    V = fnr();

    if (G == R) {
        P = P - 5;
    } else if (G == S) {
        P = P + 5;
    } else if (G == T) {
        P = P + P;
        bc_print_str_ln("YOU HIT THE JACKPOT!!!");
    } else if (G == U) {
        P = P + 1;
    } else if (G == V) {
        P = P - (int)(P * 0.5);
    } else if (G > 5) {
        goto line_12;
    }

    if (P > 500) {
        bc_print_str("!!!!YOU WIN!!!! WITH ");
        bc_print_num_semi(P);
        bc_print_str_ln("POINTS.");
        basic_compat_cleanup();
        return;
    }

    bc_print_str("YOU HAVE");
    bc_print_num_semi(P);
    bc_print_str_ln("POINTS.");
    bc_print_ln();
    goto line_12;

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
