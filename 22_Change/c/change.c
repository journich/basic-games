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
    double A, P, C, M, N;
    int D, E, F, G, H, I, J, K;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-5: Title */
    bc_tab(33); bc_print_str_ln("CHANGE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 6-8: Instructions */
    bc_print_str_ln("I, YOUR FRIENDLY MICROCOMPUTER, WILL DETERMINE");
    bc_print_str_ln("THE CORRECT CHANGE FOR ITEMS COSTING UP TO $100.");
    bc_print_ln();
    bc_print_ln();

line_10:
    bc_print_str("COST OF ITEM");
    A = bc_input_num_default();
    bc_print_str("AMOUNT OF PAYMENT");
    P = bc_input_num_default();

    C = P - A;
    M = C;

    if (C == 0) {
        bc_print_str_ln("CORRECT AMOUNT, THANK YOU.");
        goto line_10;
    }

    if (C < 0) {
        bc_print_str("SORRY, YOU HAVE SHORT-CHANGED ME $");
        bc_print_num_ln(A - P);
        goto line_10;
    }

    bc_print_str("YOUR CHANGE, $");
    bc_print_num_ln(C);

    /* Ten dollar bills */
    D = bc_int(C / 10);
    if (D != 0) {
        bc_print_num_semi(D);
        bc_print_str_ln("TEN DOLLAR BILL(S)");
    }
    C = M - (D * 10);

    /* Five dollar bills */
    E = bc_int(C / 5);
    if (E != 0) {
        bc_print_num_semi(E);
        bc_print_str_ln("FIVE DOLLARS BILL(S)");
    }
    C = M - (D * 10 + E * 5);

    /* One dollar bills */
    F = bc_int(C);
    if (F != 0) {
        bc_print_num_semi(F);
        bc_print_str_ln("ONE DOLLAR BILL(S)");
    }
    C = M - (D * 10 + E * 5 + F);
    C = C * 100;
    N = C;

    /* Half dollars */
    G = bc_int(C / 50);
    if (G != 0) {
        bc_print_num_semi(G);
        bc_print_str_ln("ONE HALF DOLLAR(S)");
    }
    C = N - (G * 50);

    /* Quarters */
    H = bc_int(C / 25);
    if (H != 0) {
        bc_print_num_semi(H);
        bc_print_str_ln("QUARTER(S)");
    }
    C = N - (G * 50 + H * 25);

    /* Dimes */
    I = bc_int(C / 10);
    if (I != 0) {
        bc_print_num_semi(I);
        bc_print_str_ln("DIME(S)");
    }
    C = N - (G * 50 + H * 25 + I * 10);

    /* Nickels */
    J = bc_int(C / 5);
    if (J != 0) {
        bc_print_num_semi(J);
        bc_print_str_ln("NICKEL(S)");
    }
    C = N - (G * 50 + H * 25 + I * 10 + J * 5);

    /* Pennies */
    K = bc_int(C + 0.5);
    if (K != 0) {
        bc_print_num_semi(K);
        bc_print_str_ln("PENNY(S)");
    }

    bc_print_str_ln("THANK YOU, COME AGAIN.");
    bc_print_ln();
    bc_print_ln();
    goto line_10;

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
