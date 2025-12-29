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

static int Q;      /* Correct answers */
static double A;   /* Correct answer */

static void check_answer(void) {
    double G = bc_input_num_default();
    if (bc_abs((G - A) / A) < 0.15) {
        bc_print_str_ln("CLOSE ENOUGH.");
        Q = Q + 1;
    } else {
        bc_print_str_ln("NOT EVEN CLOSE....");
    }
    bc_print_str("CORRECT ANSWER IS ");
    bc_print_num_ln(A);
    bc_print_ln();
}

static void run_game(void) {
    int V;
    double T;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(33); bc_print_str_ln("KINEMA");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

line_100:
    bc_print_ln();
    bc_print_ln();
    Q = 0;

    /* Line 110: Generate velocity */
    V = 5 + bc_int(35 * bc_rnd());
    bc_print_str("A BALL IS THROWN UPWARDS AT");
    bc_print_num_semi(V);
    bc_print_str_ln("METERS PER SECOND.");
    bc_print_ln();

    /* Question 1: Maximum height */
    A = 0.05 * V * V;
    bc_print_str("HOW HIGH WILL IT GO (IN METERS)");
    check_answer();

    /* Question 2: Time to return */
    A = (double)V / 5;
    bc_print_str("HOW LONG UNTIL IT RETURNS (IN SECONDS)");
    check_answer();

    /* Question 3: Velocity at time T */
    T = 1 + (double)bc_int(2 * V * bc_rnd()) / 10;
    A = V - 10 * T;
    bc_print_str("WHAT WILL ITS VELOCITY BE AFTER");
    bc_print_num_semi(T);
    bc_print_str("SECONDS");
    check_answer();

    /* Results */
    bc_print_ln();
    bc_print_num_semi(Q);
    bc_print_str("RIGHT OUT OF 3.");
    if (Q >= 2) {
        bc_print_str_ln("  NOT BAD.");
    } else {
        bc_print_ln();
    }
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
