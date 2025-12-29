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
    int N, Q, K, Z;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 20-40: Title */
    bc_tab(31); bc_print_str_ln("23 MATCHES");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 80-130: Instructions */
    bc_print_str_ln(" THIS IS A GAME CALLED '23 MATCHES'.");
    bc_print_ln();
    bc_print_str_ln("WHEN IT IS YOUR TURN, YOU MAY TAKE ONE, TWO, OR THREE");
    bc_print_str_ln("MATCHES. THE OBJECT OF THE GAME IS NOT TO HAVE TO TAKE");
    bc_print_str_ln("THE LAST MATCH.");
    bc_print_ln();
    bc_print_str_ln("LET'S FLIP A COIN TO SEE WHO GOES FIRST.");
    bc_print_str_ln("IF IT COMES UP HEADS, I WILL WIN THE TOSS.");
    bc_print_ln();

    N = 23;
    Q = bc_int(2 * bc_rnd());

    if (Q == 1) {
        bc_print_str_ln("HEADS! I WIN! HA! HA!");
        bc_print_str_ln("PREPARE TO LOSE, MEATBALL-NOSE!!");
        bc_print_ln();
        bc_print_str_ln("I TAKE 2 MATCHES");
        N = N - 2;
        bc_print_str("THE NUMBER OF MATCHES IS NOW");
        bc_print_num_ln(N);
        bc_print_ln();
        bc_print_str_ln("YOUR TURN -- YOU MAY TAKE 1, 2 OR 3 MATCHES.");
    } else {
        bc_print_str_ln("TAILS! YOU GO FIRST. ");
        bc_print_ln();
    }

line_300:
    bc_print_str("HOW MANY DO YOU WISH TO REMOVE");
    K = (int)bc_input_num_default();

    if (K > 3 || K <= 0) {
        bc_print_str_ln("VERY FUNNY! DUMMY!");
        bc_print_str_ln("DO YOU WANT TO PLAY OR GOOF AROUND?");
        bc_print_str("NOW, HOW MANY MATCHES DO YOU WANT");
        goto line_300;
    }

    N = N - K;
    bc_print_str("THERE ARE NOW");
    bc_print_num_semi(N);
    bc_print_str_ln("MATCHES REMAINING.");

    if (N <= 1) {
        bc_print_str_ln("YOU WON, FLOPPY EARS !");
        bc_print_str_ln("THINK YOU'RE PRETTY SMART !");
        bc_print_str_ln("LETS PLAY AGAIN AND I'LL BLOW YOUR SHOES OFF !!");
        basic_compat_cleanup();
        return;
    }

    /* Computer's turn - calculate optimal move */
    if (N == 4) {
        Z = 3;
    } else if (N == 3) {
        Z = 2;
    } else if (N == 2) {
        Z = 1;
    } else {
        Z = 4 - K;
    }

    bc_print_str("MY TURN ! I REMOVE");
    bc_print_num_semi(Z);
    bc_print_str_ln("MATCHES");
    N = N - Z;

    if (N <= 1) {
        bc_print_ln();
        bc_print_str_ln("YOU POOR BOOB! YOU TOOK THE LAST MATCH! I GOTCHA!!");
        bc_print_str_ln("HA ! HA ! I BEAT YOU !!!");
        bc_print_ln();
        bc_print_str_ln("GOOD BYE LOSER!");
        basic_compat_cleanup();
        return;
    }

    bc_print_str("THE NUMBER OF MATCHES IS NOW");
    bc_print_num_ln(N);
    bc_print_ln();
    goto line_300;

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
