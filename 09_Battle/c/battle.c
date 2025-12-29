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
#include <math.h>
#include "basic_compat.h"

static int F[7][7], H_arr[7][7];
static int A[5], B[5], C_arr[7], L[4];
static int N, D, M, K, X, Y, R_val, C_val;
static double S_hits, H_hits;
static int Z, Z1, Z2;

static void run_game(void);
static void place_ships(void);

static void run_game(void) {
    int I, J;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 5-7: Title */
    bc_tab(33); bc_print_str_ln("BATTLE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");

line_50:
    /* Lines 50-54: Initialize F array */
    for (X = 1; X <= 6; X++) {
        for (Y = 1; Y <= 6; Y++) {
            F[X][Y] = 0;
        }
    }

    /* Ship placement algorithm */
    place_ships();

    /* Lines 1010-1070: Print the coded fleet disposition */
    bc_print_ln();
    bc_print_str_ln("THE FOLLOWING CODE OF THE BAD GUYS' FLEET DISPOSITION");
    bc_print_str_ln("HAS BEEN CAPTURED BUT NOT DECODED:");
    bc_print_ln();

    /* Lines 1050-1065: Copy and print H array */
    for (I = 1; I <= 6; I++) {
        for (J = 1; J <= 6; J++) {
            H_arr[I][J] = F[J][I];
        }
    }

    for (I = 1; I <= 6; I++) {
        for (J = 1; J <= 6; J++) {
            bc_print_num_semi(H_arr[I][J]);
        }
        bc_print_ln();
    }

    /* Lines 1070-1100 */
    bc_print_ln();
    bc_print_str_ln("DE-CODE IT AND USE IT IF YOU CAN");
    bc_print_str_ln("BUT KEEP THE DE-CODING METHOD A SECRET.");
    bc_print_ln();

    /* Lines 1110-1150: Initialize for game */
    for (I = 1; I <= 6; I++) {
        for (J = 1; J <= 6; J++) {
            H_arr[I][J] = 0;
        }
    }

    for (I = 1; I <= 3; I++) {
        L[I] = 0;
    }

    C_arr[1] = 2; C_arr[2] = 2;
    C_arr[3] = 1; C_arr[4] = 1;
    C_arr[5] = 0; C_arr[6] = 0;

    S_hits = 0;
    H_hits = 0;

    /* Lines 1170-1180: Main game loop */
    bc_print_str_ln("START GAME");

line_1180:
    bc_print_str("? ");
    X = (int)bc_input_num_default();
    Y = (int)bc_input_num_default();

    /* Lines 1190-1220: Validate input */
    if (X < 1 || X > 6 || bc_int(X) != bc_abs(X)) goto line_1210;
    if (Y > 0 && Y < 7 && bc_int(Y) == bc_abs(Y)) goto line_1230;

line_1210:
    bc_print_str_ln("INVALID INPUT.  TRY AGAIN.");
    goto line_1180;

line_1230:
    R_val = 7 - Y;
    C_val = X;

    /* Line 1250: Check if water */
    if (F[R_val][C_val] > 0) goto line_1290;

    S_hits = S_hits + 1;
    bc_print_str_ln("SPLASH!  TRY AGAIN.");
    goto line_1180;

line_1290:
    /* Line 1290: Check if ship already sunk */
    if (C_arr[F[R_val][C_val]] < 4) goto line_1340;

    bc_print_str_ln("THERE USED TO BE A SHIP AT THAT POINT, BUT YOU SUNK IT.");
    bc_print_str_ln("SPLASH!  TRY AGAIN.");
    S_hits = S_hits + 1;
    goto line_1180;

line_1340:
    /* Line 1340: Check if already hit this spot */
    if (H_arr[R_val][C_val] > 0) goto line_1420;

    /* Line 1350-1400: Record hit */
    H_hits = H_hits + 1;
    H_arr[R_val][C_val] = F[R_val][C_val];
    bc_print_str("A DIRECT HIT ON SHIP NUMBER");
    bc_print_num_ln(F[R_val][C_val]);
    C_arr[F[R_val][C_val]] = C_arr[F[R_val][C_val]] + 1;

    if (C_arr[F[R_val][C_val]] >= 4) goto line_1470;
    bc_print_str_ln("TRY AGAIN.");
    goto line_1180;

line_1420:
    bc_print_str("YOU ALREADY PUT A HOLE IN SHIP NUMBER");
    bc_print_num_semi(F[R_val][C_val]);
    bc_print_str_ln("AT THAT POINT.");
    bc_print_str_ln("SPLASH!  TRY AGAIN.");
    S_hits = S_hits + 1;
    goto line_1180;

line_1470:
    /* Line 1470-1530: Ship sunk */
    L[(int)((F[R_val][C_val] - 1) / 2) + 1] = L[(int)((F[R_val][C_val] - 1) / 2) + 1] + 1;
    bc_print_str_ln("AND YOU SUNK IT.  HURRAH FOR THE GOOD GUYS.");
    bc_print_str_ln("SO FAR, THE BAD GUYS HAVE LOST");
    bc_print_num_semi(L[1]);
    bc_print_str("DESTROYER(S),");
    bc_print_num_semi(L[2]);
    bc_print_str("CRUISER(S), AND");
    bc_print_num_semi(L[3]);
    bc_print_str_ln("AIRCRAFT CARRIER(S).");
    bc_print_str("YOUR CURRENT SPLASH/HIT RATIO IS");
    bc_print_num_ln(S_hits / H_hits);

    if ((L[1] + L[2] + L[3]) < 6) goto line_1180;

    /* Lines 1540-1620: Game won */
    bc_print_ln();
    bc_print_str_ln("YOU HAVE TOTALLY WIPED OUT THE BAD GUYS' FLEET");
    bc_print_str("WITH A FINAL SPLASH/HIT RATIO OF");
    bc_print_num_ln(S_hits / H_hits);

    if (S_hits / H_hits > 0) goto line_1590;
    bc_print_str_ln("CONGRATULATIONS -- A DIRECT HIT EVERY TIME.");

line_1590:
    bc_print_ln();
    bc_print_str_ln("****************************");
    bc_print_ln();
    goto line_50;

    basic_compat_cleanup();
}

static void place_ships(void) {
    int I, J, K_val, A_val, B_val;

    /* Lines 60-1000: Place ships */
    for (I = 1; I <= 3; I++) {
        N = 4 - I;  /* Ship size: 3, 2, 1 */

        for (J = 1; J <= 2; J++) {
line_90:
            A_val = bc_int(6 * bc_rnd() + 1);
            B_val = bc_int(6 * bc_rnd() + 1);
            D = bc_int(4 * bc_rnd() + 1);

            if (F[A_val][B_val] > 0) goto line_90;

            M = 0;

            /* ON D GOTO 150, 340, 550, 740 */
            switch (D) {
                case 1: goto line_150;
                case 2: goto line_340;
                case 3: goto line_550;
                case 4: goto line_740;
            }

line_150:
            /* Direction 1: Horizontal (positive Y) */
            B[1] = B_val;
            B[2] = 7; B[3] = 7;

            for (K_val = 1; K_val <= N; K_val++) {
                if (M > 1) goto line_230;
                if (B[K_val] == 6) goto line_230;
                if (F[A_val][B[K_val] + 1] > 0) goto line_230;
                B[K_val + 1] = B[K_val] + 1;
                goto line_280;

line_230:
                M = 2;
                /* Find minimum of B[1], B[2], B[3] */
                if (B[1] < B[2] && B[1] < B[3]) Z = B[1];
                if (B[2] < B[1] && B[2] < B[3]) Z = B[2];
                if (B[3] < B[1] && B[3] < B[2]) Z = B[3];

                if (Z == 1) goto line_90;
                if (F[A_val][Z - 1] > 0) goto line_90;
                B[K_val + 1] = Z - 1;
line_280:
                ;
            }

            F[A_val][B_val] = 9 - 2 * I - J;
            for (K_val = 1; K_val <= N; K_val++) {
                F[A_val][B[K_val + 1]] = F[A_val][B_val];
            }
            goto line_990;

line_340:
            /* Direction 2: Diagonal (negative X, negative Y) */
            A[1] = A_val;
            B[1] = B_val;
            A[2] = 0; A[3] = 0; B[2] = 0; B[3] = 0;

            for (K_val = 1; K_val <= N; K_val++) {
                if (M > 1) goto line_450;
                if (A[K_val] == 1 || B[K_val] == 1) goto line_450;
                if (F[A[K_val] - 1][B[K_val] - 1] > 0) goto line_450;
                if (F[A[K_val] - 1][B[K_val]] > 0 && F[A[K_val] - 1][B[K_val]] == F[A[K_val]][B[K_val] - 1]) goto line_450;
                A[K_val + 1] = A[K_val] - 1;
                B[K_val + 1] = B[K_val] - 1;
                goto line_530;

line_450:
                M = 2;
                if (A[1] > A[2] && A[1] > A[3]) Z1 = A[1];
                if (A[2] > A[1] && A[2] > A[3]) Z1 = A[2];
                if (A[3] > A[1] && A[3] > A[2]) Z1 = A[3];
                if (B[1] > B[2] && B[1] > B[3]) Z2 = B[1];
                if (B[2] > B[1] && B[2] > B[3]) Z2 = B[2];
                if (B[3] > B[1] && B[3] > B[2]) Z2 = B[3];

                if (Z1 == 6 || Z2 == 6) goto line_90;
                if (F[Z1 + 1][Z2 + 1] > 0) goto line_90;
                if (F[Z1][Z2 + 1] > 0 && F[Z1][Z2 + 1] == F[Z1 + 1][Z2]) goto line_90;
                A[K_val + 1] = Z1 + 1;
                B[K_val + 1] = Z2 + 1;
line_530:
                ;
            }
            goto line_950;

line_550:
            /* Direction 3: Vertical (positive X) */
            A[1] = A_val;
            A[2] = 7; A[3] = 7;

            for (K_val = 1; K_val <= N; K_val++) {
                if (M > 1) goto line_630;
                if (A[K_val] == 6) goto line_630;
                if (F[A[K_val] + 1][B_val] > 0) goto line_630;
                A[K_val + 1] = A[K_val] + 1;
                goto line_680;

line_630:
                M = 2;
                if (A[1] < A[2] && A[1] < A[3]) Z = A[1];
                if (A[2] < A[1] && A[2] < A[3]) Z = A[2];
                if (A[3] < A[1] && A[3] < A[2]) Z = A[3];

                if (Z == 1) goto line_90;
                if (F[Z - 1][B_val] > 0) goto line_90;
                A[K_val + 1] = Z - 1;
line_680:
                ;
            }

            F[A_val][B_val] = 9 - 2 * I - J;
            for (K_val = 1; K_val <= N; K_val++) {
                F[A[K_val + 1]][B_val] = F[A_val][B_val];
            }
            goto line_990;

line_740:
            /* Direction 4: Diagonal (positive X, negative Y) */
            A[1] = A_val;
            B[1] = B_val;
            A[2] = 7; A[3] = 7;
            B[2] = 0; B[3] = 0;

            for (K_val = 1; K_val <= N; K_val++) {
                if (M > 1) goto line_860;
                if (A[K_val] == 6 || B[K_val] == 1) goto line_860;
                if (F[A[K_val] + 1][B[K_val] - 1] > 0) goto line_860;
                if (F[A[K_val] + 1][B[K_val]] > 0 && F[A[K_val] + 1][B[K_val]] == F[A[K_val]][B[K_val] - 1]) goto line_860;
                A[K_val + 1] = A[K_val] + 1;
                B[K_val + 1] = B[K_val] - 1;
                goto line_940;

line_860:
                M = 2;
                if (A[1] < A[2] && A[1] < A[3]) Z1 = A[1];
                if (A[2] < A[1] && A[2] < A[3]) Z1 = A[2];
                if (A[3] < A[1] && A[3] < A[2]) Z1 = A[3];
                if (B[1] > B[2] && B[1] > B[3]) Z2 = B[1];
                if (B[2] > B[1] && B[2] > B[3]) Z2 = B[2];
                if (B[3] > B[1] && B[3] > B[2]) Z2 = B[3];

                if (Z1 == 1 || Z2 == 6) goto line_90;
                if (F[Z1 - 1][Z2 + 1] > 0) goto line_90;
                if (F[Z1][Z2 + 1] > 0 && F[Z1][Z2 + 1] == F[Z1 - 1][Z2]) goto line_90;
                A[K_val + 1] = Z1 - 1;
                B[K_val + 1] = Z2 + 1;
line_940:
                ;
            }

line_950:
            F[A_val][B_val] = 9 - 2 * I - J;
            for (K_val = 1; K_val <= N; K_val++) {
                F[A[K_val + 1]][B[K_val + 1]] = F[A_val][B_val];
            }

line_990:
            ; /* Next J */
        }
    }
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
