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
    double B, C, F, G, H, I, J, K;
    int X, Y;
    char a_str[256], d_str[256], z_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-6: Title */
    bc_tab(30); bc_print_str_ln("CHIEF");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 10-50: Introduction */
    bc_print_str_ln("I AM CHIEF NUMBERS FREEK, THE GREAT INDIAN MATH GOD.");
    bc_print_str("ARE YOU READY TO TAKE THE TEST YOU CALLED ME OUT FOR");
    strcpy(a_str, bc_input_str_default());
    if (strcmp(a_str, "YES") != 0) {
        bc_print_str_ln("SHUT UP, PALE FACE WITH WISE TONGUE.");
    }

    /* Lines 60-80: Instructions */
    bc_print_str_ln(" TAKE A NUMBER AND ADD 3. DIVIDE THIS NUMBER BY 5 AND");
    bc_print_str_ln("MULTIPLY BY 8. DIVIDE BY 5 AND ADD THE SAME. SUBTRACT 1.");
    bc_print_str("  WHAT DO YOU HAVE");
    B = bc_input_num_default();

    /* Line 100: Calculate number */
    C = (B + 1 - 5) * 5 / 8 * 5 - 3;

    /* Lines 110-120: Make prediction */
    bc_print_str("I BET YOUR NUMBER WAS");
    bc_print_num_semi(C);
    bc_print_str(". AM I RIGHT");
    strcpy(d_str, bc_input_str_default());

    if (strcmp(d_str, "YES") == 0) goto line_500;

    /* Lines 140-250: Show work */
    bc_print_str("WHAT WAS YOUR ORIGINAL NUMBER");
    K = bc_input_num_default();
    F = K + 3;
    G = F / 5;
    H = G * 8;
    I = H / 5 + 5;
    J = I - 1;

    bc_print_str_ln("SO YOU THINK YOU'RE SO SMART, EH?");
    bc_print_str_ln("NOW WATCH.");
    bc_print_num_semi(K);
    bc_print_str("PLUS 3 EQUALS");
    bc_print_num_semi(F);
    bc_print_str(". THIS DIVIDED BY 5 EQUALS");
    bc_print_num_semi(G);
    bc_print_str(";");
    bc_print_str("THIS TIMES 8 EQUALS");
    bc_print_num_semi(H);
    bc_print_str_ln(". IF WE DIVIDE BY 5 AND ADD 5,");
    bc_print_str("WE GET");
    bc_print_num_semi(I);
    bc_print_str(", WHICH, MINUS 1, EQUALS");
    bc_print_num_semi(J);
    bc_print_str_ln(".");
    bc_print_str("NOW DO YOU BELIEVE ME");
    strcpy(z_str, bc_input_str_default());

    if (strcmp(z_str, "YES") == 0) goto line_500;

    /* Lines 295-470: Lightning bolt */
    bc_print_str_ln("YOU HAVE MADE ME MAD!!!");
    bc_print_str_ln("THERE MUST BE A GREAT LIGHTNING BOLT!");
    bc_print_ln();
    bc_print_ln();

    for (X = 30; X >= 22; X--) {
        bc_tab(X);
        bc_print_str_ln("X X");
    }
    bc_tab(21); bc_print_str_ln("X XXX");
    bc_tab(20); bc_print_str_ln("X   X");
    bc_tab(19); bc_print_str_ln("XX X");
    for (Y = 20; Y >= 13; Y--) {
        bc_tab(Y);
        bc_print_str_ln("X X");
    }
    bc_tab(12); bc_print_str_ln("XX");
    bc_tab(11); bc_print_str_ln("X");
    bc_tab(10); bc_print_str_ln("*");
    bc_print_ln();
    bc_print_str_ln("#########################");
    bc_print_ln();
    bc_print_str_ln("I HOPE YOU BELIEVE ME NOW, FOR YOUR SAKE!!");
    goto line_520;

line_500:
    bc_print_str_ln("BYE!!!");

line_520:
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
