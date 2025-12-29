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

/* Global variables - matching BASIC variables */
static int W[26][26];   /* Wall array - W(H,V) in BASIC, 1-indexed */
static int V_arr[26][26]; /* Vertical passage array */
static int H_dim, V_dim; /* Maze dimensions */
static int Q, Z;        /* Flags */
static int C;           /* Counter */
static int R, S;        /* Current position */
static int X;           /* Random choice / exit column */

static void run_game(void) {
    int I, J;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(28); bc_print_str_ln("AMAZING PROGRAM");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

line_100:
    /* Line 100: Get dimensions */
    bc_print_str("WHAT ARE YOUR WIDTH AND LENGTH");
    H_dim = (int)bc_input_num_default();
    V_dim = (int)bc_input_num_default();

    /* Lines 102-104: Validate dimensions */
    if (H_dim == 1 || V_dim == 1) {
        bc_print_str_ln("MEANINGLESS DIMENSIONS.  TRY AGAIN.");
        goto line_100;
    }

    /* Line 110: DIM W(H,V),V(H,V) - already allocated statically */
    /* Initialize arrays to 0 */
    for (I = 0; I <= H_dim; I++) {
        for (J = 0; J <= V_dim; J++) {
            W[I][J] = 0;
            V_arr[I][J] = 0;
        }
    }

    /* Lines 120-150: Print blank lines */
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 160: Initialize */
    Q = 0;
    Z = 0;
    X = bc_int(bc_rnd() * H_dim + 1);

    /* Lines 165-190: Print top border */
    for (I = 1; I <= H_dim; I++) {
        if (I == X) {
            bc_print_str(".  ");  /* Line 173: Opening */
        } else {
            bc_print_str(".--");  /* Line 171: Wall */
        }
    }
    bc_print_str_ln(".");  /* Line 190 */

    /* Line 195: Initialize starting position */
    C = 1;
    W[X][1] = C;
    C = C + 1;

    /* Line 200: Set current position */
    R = X;
    S = 1;
    goto line_260;

line_210:
    if (R != H_dim) goto line_240;
    /* Line 215 */
    if (S != V_dim) goto line_230;
    /* Line 220 */
    R = 1;
    S = 1;
    goto line_250;
line_230:
    R = 1;
    S = S + 1;
    goto line_250;
line_240:
    R = R + 1;
line_250:
    if (W[R][S] == 0) goto line_210;

line_260:
    if (R - 1 == 0) goto line_530;
    /* Line 265 */
    if (W[R-1][S] != 0) goto line_530;
    /* Line 270 */
    if (S - 1 == 0) goto line_390;
    /* Line 280 */
    if (W[R][S-1] != 0) goto line_390;
    /* Line 290 */
    if (R == H_dim) goto line_330;
    /* Line 300 */
    if (W[R+1][S] != 0) goto line_330;
    /* Lines 310-320 */
    X = bc_int(bc_rnd() * 3 + 1);
    if (X == 1) goto line_790;
    if (X == 2) goto line_820;
    goto line_860;

line_330:
    if (S != V_dim) goto line_340;
    /* Line 334 */
    if (Z == 1) goto line_370;
    /* Line 338 */
    Q = 1;
    goto line_350;
line_340:
    if (W[R][S+1] != 0) goto line_370;
line_350:
    X = bc_int(bc_rnd() * 3 + 1);
    /* Line 360 */
    if (X == 1) goto line_790;
    if (X == 2) goto line_820;
    goto line_910;
line_370:
    X = bc_int(bc_rnd() * 2 + 1);
    /* Line 380 */
    if (X == 1) goto line_790;
    goto line_820;

line_390:
    if (R == H_dim) goto line_470;
    /* Line 400 */
    if (W[R+1][S] != 0) goto line_470;
    /* Line 405 */
    if (S != V_dim) goto line_420;
    /* Line 410 */
    if (Z == 1) goto line_450;
    /* Line 415 */
    Q = 1;
    goto line_430;
line_420:
    if (W[R][S+1] != 0) goto line_450;
line_430:
    X = bc_int(bc_rnd() * 3 + 1);
    /* Line 440 */
    if (X == 1) goto line_790;
    if (X == 2) goto line_860;
    goto line_910;
line_450:
    X = bc_int(bc_rnd() * 2 + 1);
    /* Line 460 */
    if (X == 1) goto line_790;
    goto line_860;

line_470:
    if (S != V_dim) goto line_490;
    /* Line 480 */
    if (Z == 1) goto line_520;
    /* Line 485 */
    Q = 1;
    goto line_500;
line_490:
    if (W[R][S+1] != 0) goto line_520;
line_500:
    X = bc_int(bc_rnd() * 2 + 1);
    /* Line 510 */
    if (X == 1) goto line_790;
    goto line_910;
line_520:
    goto line_790;

line_530:
    if (S - 1 == 0) goto line_670;
    /* Line 540 */
    if (W[R][S-1] != 0) goto line_670;
    /* Line 545 */
    if (R == H_dim) goto line_610;
    /* Line 547 */
    if (W[R+1][S] != 0) goto line_610;
    /* Line 550 */
    if (S != V_dim) goto line_560;
    /* Line 552 */
    if (Z == 1) goto line_590;
    /* Line 554 */
    Q = 1;
    goto line_570;
line_560:
    if (W[R][S+1] != 0) goto line_590;
line_570:
    X = bc_int(bc_rnd() * 3 + 1);
    /* Line 580 */
    if (X == 1) goto line_820;
    if (X == 2) goto line_860;
    goto line_910;
line_590:
    X = bc_int(bc_rnd() * 2 + 1);
    /* Line 600 */
    if (X == 1) goto line_820;
    goto line_860;

line_610:
    if (S != V_dim) goto line_630;
    /* Line 620 */
    if (Z == 1) goto line_660;
    /* Line 625 */
    Q = 1;
    goto line_640;
line_630:
    if (W[R][S+1] != 0) goto line_660;
line_640:
    X = bc_int(bc_rnd() * 2 + 1);
    /* Line 650 */
    if (X == 1) goto line_820;
    goto line_910;
line_660:
    goto line_820;

line_670:
    if (R == H_dim) goto line_740;
    /* Line 680 */
    if (W[R+1][S] != 0) goto line_740;
    /* Line 685 */
    if (S != V_dim) goto line_700;
    /* Line 690 */
    if (Z == 1) goto line_730;
    /* Line 695 */
    Q = 1;
    goto line_710;
line_700:
    if (W[R][S+1] != 0) goto line_730;
line_710:
    X = bc_int(bc_rnd() * 2 + 1);
    /* Line 720 */
    if (X == 1) goto line_860;
    goto line_910;
line_730:
    goto line_860;

line_740:
    if (S != V_dim) goto line_760;
    /* Line 750 */
    if (Z == 1) goto line_780;
    /* Line 755 */
    Q = 1;
    goto line_770;
line_760:
    if (W[R][S+1] != 0) goto line_780;
line_770:
    goto line_910;
line_780:
    goto line_1000;

line_790:
    /* Move left */
    W[R-1][S] = C;
    C = C + 1;
    V_arr[R-1][S] = 2;
    R = R - 1;
    if (C == H_dim * V_dim + 1) goto line_1010;
    Q = 0;
    goto line_260;

line_820:
    /* Move up */
    W[R][S-1] = C;
    C = C + 1;
    V_arr[R][S-1] = 1;
    S = S - 1;
    if (C == H_dim * V_dim + 1) goto line_1010;
    Q = 0;
    goto line_260;

line_860:
    /* Move right */
    W[R+1][S] = C;
    C = C + 1;
    if (V_arr[R][S] == 0) {
        V_arr[R][S] = 2;  /* Line 880 */
    } else {
        V_arr[R][S] = 3;  /* Line 875 */
    }
    R = R + 1;
    if (C == H_dim * V_dim + 1) goto line_1010;
    /* Line 905 */
    goto line_530;

line_910:
    if (Q == 1) goto line_960;
    /* Line 920 */
    W[R][S+1] = C;
    C = C + 1;
    if (V_arr[R][S] == 0) {
        V_arr[R][S] = 1;  /* Line 940 */
    } else {
        V_arr[R][S] = 3;  /* Line 930 */
    }
    /* Line 950 */
    S = S + 1;
    if (C == H_dim * V_dim + 1) goto line_1010;
    /* Line 955 */
    goto line_260;

line_960:
    Z = 1;
    /* Line 970 */
    if (V_arr[R][S] == 0) goto line_980;
    /* Line 975 */
    V_arr[R][S] = 3;
    Q = 0;
    goto line_1000;
line_980:
    V_arr[R][S] = 1;
    Q = 0;
    R = 1;
    S = 1;
    goto line_250;

line_1000:
    goto line_210;

line_1010:
    /* Create exit at bottom */
    if (Z == 1) goto line_1015;
    /* Line 1011 */
    X = bc_int(bc_rnd() * H_dim + 1);
    /* Line 1012 */
    if (V_arr[X][V_dim] == 0) {
        V_arr[X][V_dim] = 1;  /* Line 1014 */
    } else {
        V_arr[X][V_dim] = 3;  /* Line 1013 */
    }

line_1015:
    /* Print the maze */
    for (J = 1; J <= V_dim; J++) {
        /* Line 1016-1017: Print vertical walls row */
        bc_print_str("I");
        for (I = 1; I <= H_dim; I++) {
            /* Line 1018 */
            if (V_arr[I][J] < 2) {
                bc_print_str("  I");  /* Line 1030 */
            } else {
                bc_print_str("   ");  /* Line 1020 */
            }
        }
        bc_print_ln();  /* Line 1041 */

        /* Line 1043-1070: Print horizontal walls row */
        for (I = 1; I <= H_dim; I++) {
            /* Lines 1045-1050 */
            if (V_arr[I][J] == 0 || V_arr[I][J] == 2) {
                bc_print_str(":--");  /* Line 1060 */
            } else {
                bc_print_str(":  ");  /* Line 1051 */
            }
        }
        bc_print_str_ln(".");  /* Line 1071 */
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
