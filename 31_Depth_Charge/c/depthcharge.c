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

static int A, B, C;  /* Submarine position */
static int G;        /* Grid dimension */
static int N;        /* Number of shots */

static void print_sonar(int X, int Y, int Z) {
    bc_print_str("SONAR REPORTS SHOT WAS ");
    if (Y > B) bc_print_str("NORTH");
    if (Y < B) bc_print_str("SOUTH");
    if (X > A) bc_print_str("EAST");
    if (X < A) bc_print_str("WEST");
    if (Y != B || X != A) bc_print_str(" AND");
    if (Z > C) bc_print_str(" TOO LOW.");
    if (Z < C) bc_print_str(" TOO HIGH.");
    if (Z == C) bc_print_str(" DEPTH OK.");
}

static void run_game(void) {
    int D, X, Y, Z;
    char a_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-6: Title */
    bc_tab(30); bc_print_str_ln("DEPTH CHARGE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 20: Get grid size */
    G = (int)bc_input_num("DIMENSION OF SEARCH AREA");
    bc_print_ln();

    /* Line 30: Calculate number of shots */
    N = bc_int(bc_log(G) / bc_log(2)) + 1;

    /* Lines 40-100: Instructions */
    bc_print_str_ln("YOU ARE THE CAPTAIN OF THE DESTROYER USS COMPUTER");
    bc_print_str_ln("AN ENEMY SUB HAS BEEN CAUSING YOU TROUBLE.  YOUR");
    bc_print_str("MISSION IS TO DESTROY IT.  YOU HAVE");
    bc_print_num_semi(N);
    bc_print_str_ln("SHOTS.");
    bc_print_str_ln("SPECIFY DEPTH CHARGE EXPLOSION POINT WITH A");
    bc_print_str_ln("TRIO OF NUMBERS -- THE FIRST TWO ARE THE");
    bc_print_str_ln("SURFACE COORDINATES; THE THIRD IS THE DEPTH.");

line_100:
    bc_print_ln();
    bc_print_str_ln("GOOD LUCK !");
    bc_print_ln();

    /* Line 110: Place submarine */
    A = bc_int(G * bc_rnd());
    B = bc_int(G * bc_rnd());
    C = bc_int(G * bc_rnd());

    /* Lines 120-140: Guessing loop */
    for (D = 1; D <= N; D++) {
        bc_print_ln();
        bc_print_str("TRIAL #");
        bc_print_num_semi(D);
        X = (int)bc_input_num_default();
        Y = (int)bc_input_num_default();
        Z = (int)bc_input_num_default();

        /* Line 130: Check for hit */
        if (bc_abs(X - A) + bc_abs(Y - B) + bc_abs(Z - C) == 0) {
            goto line_300;
        }

        /* Line 140: Print sonar report */
        print_sonar(X, Y, Z);
        bc_print_ln();
    }

    /* Lines 200-210: Out of shots */
    bc_print_ln();
    bc_print_str_ln("YOU HAVE BEEN TORPEDOED!  ABANDON SHIP!");
    bc_print_str("THE SUBMARINE WAS AT");
    bc_print_num_semi(A);
    bc_print_str(",");
    bc_print_num_semi(B);
    bc_print_str(",");
    bc_print_num_ln(C);
    goto line_400;

line_300:
    /* Line 300: Victory */
    bc_print_ln();
    bc_print_str("B O O M ! ! YOU FOUND IT IN");
    bc_print_num_semi(D);
    bc_print_str_ln("TRIES!");

line_400:
    /* Lines 400-420: Play again */
    bc_print_ln();
    bc_print_ln();
    strcpy(a_str, bc_input_str("ANOTHER GAME (Y OR N)"));
    if (strcmp(a_str, "Y") == 0) goto line_100;
    bc_print_str_ln("OK.  HOPE YOU ENJOYED YOURSELF.");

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
