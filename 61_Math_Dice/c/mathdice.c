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
    int N, D, A, T, T1, T2;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(31); bc_print_str_ln("MATH DICE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 40-80: Instructions */
    bc_print_str_ln("THIS PROGRAM GENERATES SUCCESSIVE PICTURES OF TWO DICE.");
    bc_print_str_ln("WHEN TWO DICE AND AN EQUAL SIGN FOLLOWED BY A QUESTION");
    bc_print_str_ln("MARK HAVE BEEN PRINTED, TYPE YOUR ANSWER AND THE RETURN KEY.");
    bc_print_str_ln("TO CONCLUDE THE LESSON, TYPE CONTROL-C AS YOUR ANSWER.");
    bc_print_ln();
    bc_print_ln();

    N = 0;

line_100:
    N = N + 1;
    D = bc_int(6 * bc_rnd() + 1);

    /* Print top of die */
    bc_print_str_ln(" ----- ");

    /* Print upper row based on die value */
    if (D == 1) {
        bc_print_str_ln("I     I");
    } else if (D == 2 || D == 3) {
        bc_print_str_ln("I *   I");
    } else {
        bc_print_str_ln("I * * I");
    }

    /* Print middle row */
    if (D == 2 || D == 4) {
        bc_print_str_ln("I     I");
    } else if (D == 6) {
        bc_print_str_ln("I * * I");
    } else {
        bc_print_str_ln("I  *  I");
    }

    /* Print lower row */
    if (D == 1) {
        bc_print_str_ln("I     I");
    } else if (D == 2 || D == 3) {
        bc_print_str_ln("I   * I");
    } else {
        bc_print_str_ln("I * * I");
    }

    bc_print_str_ln(" ----- ");
    bc_print_ln();

    if (N == 2) goto line_500;

    bc_print_str_ln("   +");
    bc_print_ln();
    A = D;
    goto line_100;

line_500:
    T = D + A;
    bc_print_str("      =");
    T1 = (int)bc_input_num_default();

    if (T1 == T) goto line_590;

    bc_print_str_ln("NO, COUNT THE SPOTS AND GIVE ANOTHER ANSWER.");
    bc_print_str("      =");
    T2 = (int)bc_input_num_default();

    if (T2 == T) goto line_590;

    bc_print_str("NO, THE ANSWER IS");
    bc_print_num_ln(T);
    goto line_600;

line_590:
    bc_print_str_ln("RIGHT!");

line_600:
    bc_print_ln();
    bc_print_str_ln("THE DICE ROLL AGAIN...");
    bc_print_ln();
    N = 0;
    goto line_100;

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
