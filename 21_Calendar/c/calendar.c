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

static int M[13];
static int D, S, N, W, G, D2, I;

static const char *months[] = {
    "", " JANUARY ", " FEBRUARY", "  MARCH  ", "  APRIL  ",
    "   MAY   ", "   JUNE  ", "   JULY  ", "  AUGUST ",
    "SEPTEMBER", " OCTOBER ", " NOVEMBER", " DECEMBER"
};

static void run_game(void) {
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(32); bc_print_str_ln("CALENDAR");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 120: Print 6 blank lines */
    for (I = 1; I <= 6; I++) {
        bc_print_str("\n");
    }

    /* Line 130: 1979 starts on Monday */
    D = -1;

    /* Line 140 */
    S = 0;

    /* Lines 160: DATA values for days in each month */
    int data[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    for (N = 0; N <= 12; N++) {
        M[N] = data[N];
    }

    /* Lines 180-590: Print each month */
    for (N = 1; N <= 12; N++) {
        /* Line 190 */
        bc_print_ln();
        bc_print_ln();
        S = S + M[N - 1];

        /* Lines 200-210: Print header */
        bc_print_str("**");
        bc_print_num_semi(S);
        bc_tab(7);
        for (I = 1; I <= 18; I++) {
            bc_print_str("*");
        }

        /* Lines 220-340: Print month name */
        bc_print_str(months[N]);

        /* Lines 350-360: Print trailer */
        for (I = 1; I <= 18; I++) {
            bc_print_str("*");
        }
        bc_print_num_semi(365 - S);
        bc_print_str_ln("**");

        /* Lines 380-390: Print day headers */
        bc_print_str("\n");
        bc_print_str_ln("     S       M       T       W       T       F       S");

        /* Lines 400-410 */
        bc_print_ln();
        for (I = 1; I <= 59; I++) {
            bc_print_str("*");
        }

        /* Lines 430-560: Print weeks */
        for (W = 1; W <= 6; W++) {
            /* Line 440 */
            bc_print_str("\n");

            /* Line 450 */
            bc_tab(4);

            /* Lines 470-530: Print days of week */
            for (G = 1; G <= 7; G++) {
                D = D + 1;
                D2 = D - S;

                if (D2 > M[N]) goto line_580;

                if (D2 > 0) {
                    bc_print_num_semi(D2);
                }
                bc_tab(4 + 8 * G);
            }

            /* Line 550 */
            if (D2 == M[N]) goto line_590;
        }
        continue;

line_580:
        D = D - G;

line_590:
        ; /* Next month */
    }

    /* Lines 610: Print 6 blank lines */
    for (I = 1; I <= 6; I++) {
        bc_print_str("\n");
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
