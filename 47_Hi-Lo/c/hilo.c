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
    int R, B, Y, A;
    char a_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(34); bc_print_str_ln("HI LO");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 100-150: Instructions */
    bc_print_str_ln("THIS IS THE GAME OF HI LO.");
    bc_print_ln();
    bc_print_str_ln("YOU WILL HAVE 6 TRIES TO GUESS THE AMOUNT OF MONEY IN THE");
    bc_print_str_ln("HI LO JACKPOT, WHICH IS BETWEEN 1 AND 100 DOLLARS.  IF YOU");
    bc_print_str_ln("GUESS THE AMOUNT, YOU WIN ALL THE MONEY IN THE JACKPOT!");
    bc_print_str_ln("THEN YOU GET ANOTHER CHANCE TO WIN MORE MONEY.  HOWEVER,");
    bc_print_str_ln("IF YOU DO NOT GUESS THE AMOUNT, THE GAME ENDS.");
    bc_print_ln();

    /* Line 160 */
    R = 0;

line_170:
    B = 0;
    bc_print_ln();

    /* Line 180: Pick amount */
    Y = bc_int(100 * bc_rnd());

line_200:
    bc_print_str("YOUR GUESS");
    A = (int)bc_input_num_default();

    /* Line 220 */
    B = B + 1;

    /* Lines 230-280 */
    if (A == Y) goto line_300;

    if (A > Y) {
        bc_print_str_ln("YOUR GUESS IS TOO HIGH.");
    } else {
        bc_print_str_ln("YOUR GUESS IS TOO LOW.");
    }

    bc_print_ln();
    if (B < 6) goto line_200;

    /* Lines 290-295: Lost */
    bc_print_str("YOU BLEW IT...TOO BAD...THE NUMBER WAS");
    bc_print_num_ln(Y);
    R = 0;
    goto line_350;

line_300:
    /* Lines 300-320: Won */
    bc_print_str("GOT IT!!!!!!!!!!   YOU WIN");
    bc_print_num_semi(Y);
    bc_print_str_ln("DOLLARS.");
    R = R + Y;
    bc_print_str("YOUR TOTAL WINNINGS ARE NOW");
    bc_print_num_semi(R);
    bc_print_str_ln("DOLLARS.");

line_350:
    /* Lines 350-380: Play again */
    bc_print_ln();
    bc_print_str("PLAY AGAIN (YES OR NO)");
    strcpy(a_str, bc_input_str_default());
    if (strcmp(a_str, "YES") == 0) goto line_170;

    bc_print_ln();
    bc_print_str_ln("SO LONG.  HOPE YOU ENJOYED YOURSELF!!!");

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
