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
    int Q, G, X, K, H, C;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-25: Title */
    bc_tab(21); bc_print_str_ln("GAME OF ROCK, SCISSORS, PAPER");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

line_30:
    Q = (int)bc_input_num("HOW MANY GAMES");
    if (Q >= 11) {
        bc_print_str_ln("SORRY, BUT WE AREN'T ALLOWED TO PLAY THAT MANY.");
        goto line_30;
    }

    H = 0;  /* Human wins */
    C = 0;  /* Computer wins */

    for (G = 1; G <= Q; G++) {
        bc_print_ln();
        bc_print_str("GAME NUMBER");
        bc_print_num_ln(G);

        X = bc_int(bc_rnd() * 3 + 1);

line_90:
        bc_print_str_ln("3=ROCK...2=SCISSORS...1=PAPER");
        K = (int)bc_input_num("1...2...3...WHAT'S YOUR CHOICE");

        if ((K - 1) * (K - 2) * (K - 3) != 0) {
            bc_print_str_ln("INVALID.");
            goto line_90;
        }

        bc_print_str_ln("THIS IS MY CHOICE...");
        if (X == 1) {
            bc_print_str_ln("...PAPER");
        } else if (X == 2) {
            bc_print_str_ln("...SCISSORS");
        } else {
            bc_print_str_ln("...ROCK");
        }

        /* Determine winner */
        if (X == K) {
            bc_print_str_ln("TIE GAME.  NO WINNER.");
        } else if (X > K) {
            if (K == 1 && X == 3) {
                bc_print_str_ln("YOU WIN!!!");
                H = H + 1;
            } else {
                bc_print_str_ln("WOW!  I WIN!!!");
                C = C + 1;
            }
        } else {
            if (X == 1 && K == 3) {
                bc_print_str_ln("WOW!  I WIN!!!");
                C = C + 1;
            } else {
                bc_print_str_ln("YOU WIN!!!");
                H = H + 1;
            }
        }
    }

    /* Final scores */
    bc_print_ln();
    bc_print_str_ln("HERE IS THE FINAL GAME SCORE:");
    bc_print_str("I HAVE WON");
    bc_print_num_semi(C);
    bc_print_str_ln("GAME(S).");
    bc_print_str("YOU HAVE WON");
    bc_print_num_semi(H);
    bc_print_str_ln("GAME(S).");
    bc_print_str("AND");
    bc_print_num_semi(Q - (C + H));
    bc_print_str_ln("GAME(S) ENDED IN A TIE.");
    bc_print_ln();
    bc_print_str_ln("THANKS FOR PLAYING!!");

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
