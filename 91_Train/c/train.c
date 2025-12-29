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
    int C, D, T, E;
    double A, V;
    char a_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 1-4: Title */
    bc_tab(33); bc_print_str_ln("TRAIN");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("TIME - SPEED DISTANCE EXERCISE");
    bc_print_ln();

line_10:
    /* Lines 10-20: Generate problem */
    C = bc_int(25 * bc_rnd()) + 40;
    D = bc_int(15 * bc_rnd()) + 5;
    T = bc_int(19 * bc_rnd()) + 20;

    /* Lines 25-35: Present problem */
    bc_print_str(" A CAR TRAVELING");
    bc_print_num_semi(C);
    bc_print_str_ln("MPH CAN MAKE A CERTAIN TRIP IN");
    bc_print_num_semi(D);
    bc_print_str("HOURS LESS THAN A TRAIN TRAVELING AT");
    bc_print_num_semi(T);
    bc_print_str_ln("MPH.");
    bc_print_str("HOW LONG DOES THE TRIP TAKE BY CAR");
    A = bc_input_num_default();

    /* Lines 45-50: Calculate correct answer */
    V = (double)D * T / (C - T);
    E = bc_int(bc_abs((V - A) * 100 / A) + 0.5);

    /* Lines 55-80: Check answer */
    if (E > 5) {
        bc_print_str("SORRY.  YOU WERE OFF BY");
        bc_print_num_semi(E);
        bc_print_str_ln("PERCENT.");
    } else {
        bc_print_str("GOOD! ANSWER WITHIN");
        bc_print_num_semi(E);
        bc_print_str_ln("PERCENT.");
    }

    bc_print_str("CORRECT ANSWER IS");
    bc_print_num_semi(V);
    bc_print_str_ln("HOURS.");

    /* Lines 90-110: Play again */
    bc_print_ln();
    bc_print_str("ANOTHER PROBLEM (YES OR NO)");
    strcpy(a_str, bc_input_str_default());
    bc_print_ln();
    if (strcmp(a_str, "YES") == 0) goto line_10;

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
