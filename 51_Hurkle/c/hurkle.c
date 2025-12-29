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

static int N = 5;   /* Number of guesses */
static int G = 10;  /* Grid size */
static int A, B;    /* Hurkle position */

static void print_direction(int X, int Y) {
    bc_print_str("GO ");
    if (Y != B) {
        if (Y > B) {
            bc_print_str("SOUTH");
        } else {
            bc_print_str("NORTH");
        }
    }
    if (X != A) {
        if (X > A) {
            bc_print_str("WEST");
        } else {
            bc_print_str("EAST");
        }
    }
    bc_print_ln();
}

static void run_game(void) {
    int K, X, Y;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(33); bc_print_str_ln("HURKLE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 210-280: Instructions */
    bc_print_ln();
    bc_print_str("A HURKLE IS HIDING ON A");
    bc_print_num_semi(G);
    bc_print_str("BY");
    bc_print_num_semi(G);
    bc_print_str_ln("GRID. HOMEBASE");
    bc_print_str_ln("ON THE GRID IS POINT 0,0 IN THE SOUTHWEST CORNER,");
    bc_print_str_ln("AND ANY POINT ON THE GRID IS DESIGNATED BY A");
    bc_print_str_ln("PAIR OF WHOLE NUMBERS SEPERATED BY A COMMA. THE FIRST");
    bc_print_str_ln("NUMBER IS THE HORIZONTAL POSITION AND THE SECOND NUMBER");
    bc_print_str_ln("IS THE VERTICAL POSITION. YOU MUST TRY TO");
    bc_print_str("GUESS THE HURKLE'S GRIDPOINT. YOU GET");
    bc_print_num_semi(N);
    bc_print_str_ln("TRIES.");
    bc_print_str_ln("AFTER EACH TRY, I WILL TELL YOU THE APPROXIMATE");
    bc_print_str_ln("DIRECTION TO GO TO LOOK FOR THE HURKLE.");
    bc_print_ln();

line_285:
    /* Lines 285-286: Place the Hurkle */
    A = bc_int(G * bc_rnd());
    B = bc_int(G * bc_rnd());

    /* Lines 310-380: Guessing loop */
    for (K = 1; K <= N; K++) {
        bc_print_str("GUESS #");
        bc_print_num_semi(K);
        X = (int)bc_input_num_default();
        Y = (int)bc_input_num_default();

        /* Line 340: Check for win */
        if (bc_abs(X - A) + bc_abs(Y - B) == 0) {
            goto line_500;
        }

        /* Lines 360-370: Print direction hint */
        print_direction(X, Y);
        bc_print_ln();
    }

    /* Lines 410-470: Out of guesses */
    bc_print_ln();
    bc_print_str("SORRY, THAT'S");
    bc_print_num_semi(N);
    bc_print_str_ln("GUESSES.");
    bc_print_str("THE HURKLE IS AT ");
    bc_print_num_semi(A);
    bc_print_str(",");
    bc_print_num_ln(B);
    bc_print_ln();
    bc_print_str_ln("LET'S PLAY AGAIN, HURKLE IS HIDING.");
    bc_print_ln();
    goto line_285;

line_500:
    /* Lines 510-540: Winner! */
    bc_print_ln();
    bc_print_str("YOU FOUND HIM IN");
    bc_print_num_semi(K);
    bc_print_str_ln("GUESSES!");
    bc_print_ln();
    bc_print_str_ln("LET'S PLAY AGAIN, HURKLE IS HIDING.");
    bc_print_ln();
    goto line_285;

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
