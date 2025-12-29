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

static int B[14], G[14];
static double F[51];
static int N, E, C, M, H, K, A, D;

/* Forward declarations */
static void gosub_200(void);
static void gosub_500(void);
static void gosub_580(int I);
static void gosub_600(void);
static void gosub_800(void);

static void run_game(void) {
    int I;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 5-7: Title */
    bc_tab(34); bc_print_str_ln("AWARI");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");

    /* Line 10: DATA 0 */
    N = 0;

line_20:
    /* Line 20 */
    bc_print_ln();
    bc_print_ln();
    E = 0;

    /* Line 25: Initialize board with 3 stones each */
    for (I = 0; I <= 12; I++) {
        B[I] = 3;
    }

    /* Line 30 */
    C = 0;
    F[N] = 0;
    B[13] = 0;
    B[6] = 0;

line_35:
    /* Line 35 */
    gosub_500();

    /* Line 40 */
    bc_print_str("YOUR MOVE");

line_100:
    bc_print_str("? ");
    M = (int)bc_input_num_default();

    /* Line 110 */
    if (M < 7 && M > 0) {
        M = M - 1;
        goto line_130;
    }

line_120:
    bc_print_str_ln("ILLEGAL MOVE");
    goto line_100;

line_130:
    if (B[M] == 0) goto line_120;

    /* Line 140 */
    H = 6;
    gosub_200();

    /* Line 150 - gosub_500 returns here, then check E */
    gosub_500();

    /* Line 45 */
    if (E == 0) goto line_80;

    /* Line 50 */
    if (M == H) {
        bc_print_str("AGAIN");
        goto line_100;
    }

    /* Line 55 */
    if (E == 0) goto line_80;

    /* Line 60 */
    bc_print_str("MY MOVE IS ");
    gosub_800();

    /* Line 65 */
    if (E == 0) goto line_80;

    /* Line 70 */
    if (M == H) {
        bc_print_str(",");
        gosub_800();
    }

    /* Line 75 */
    if (E > 0) goto line_35;

line_80:
    /* Line 80 */
    bc_print_ln();
    bc_print_str_ln("GAME OVER");

    /* Line 85 */
    D = B[6] - B[13];
    if (D < 0) {
        bc_print_str("I WIN BY");
        bc_print_num_semi(-D);
        bc_print_str_ln("POINTS");
        goto line_20;
    }

    /* Line 90 */
    N = N + 1;
    if (D == 0) {
        bc_print_str_ln("DRAWN GAME");
        goto line_20;
    }

    /* Line 95 */
    bc_print_str("YOU WIN BY");
    bc_print_num_semi(D);
    bc_print_str_ln("POINTS");
    goto line_20;

    basic_compat_cleanup();
}

static void gosub_200(void) {
    int I;

    /* Line 200 */
    K = M;
    gosub_600();

    /* Line 205 */
    E = 0;
    if (K > 6) K = K - 7;

    /* Line 210 */
    C = C + 1;
    if (C < 9) {
        F[N] = F[N] * 6 + K;
    }

    /* Lines 215-235 */
    for (I = 0; I <= 5; I++) {
        if (B[I] != 0) goto line_230;
    }
    return;

line_230:
    for (I = 7; I <= 12; I++) {
        if (B[I] != 0) {
            E = 1;
            return;
        }
    }
    return;
}

static void gosub_500(void) {
    int I;

    /* Line 500 */
    bc_print_ln();
    bc_print_str("   ");

    /* Lines 505-510: Print top row (computer's pits, right to left) */
    for (I = 12; I >= 7; I--) {
        gosub_580(I);
    }

    /* Lines 515-520: Print stores */
    bc_print_ln();
    gosub_580(13);
    bc_print_str("                       ");
    bc_print_num_ln(B[6]);

    /* Lines 520-530: Print bottom row (player's pits) */
    bc_print_str("   ");
    for (I = 0; I <= 5; I++) {
        gosub_580(I);
    }

    /* Line 535 */
    bc_print_ln();
    bc_print_ln();
}

static void gosub_580(int I) {
    /* Lines 580-585 */
    if (B[I] < 10) bc_print_str(" ");
    bc_print_num_semi(B[I]);
}

static void gosub_600(void) {
    int P;

    /* Line 600 */
    P = B[M];
    B[M] = 0;

    /* Lines 605-610 */
    for (; P >= 1; P--) {
        M = M + 1;
        if (M > 13) M = M - 14;
        B[M] = B[M] + 1;
    }

    /* Lines 615-625 */
    if (B[M] == 1 && M != 6 && M != 13 && B[12 - M] != 0) {
        /* Line 625 */
        B[H] = B[H] + B[12 - M] + 1;
        B[M] = 0;
        B[12 - M] = 0;
    }
}

static void gosub_800(void) {
    int I, J, L, R, Q;

    /* Line 800 */
    D = -99;
    H = 13;

    /* Line 805 */
    for (I = 0; I <= 13; I++) {
        G[I] = B[I];
    }

    /* Lines 810-885 */
    for (J = 7; J <= 12; J++) {
        if (B[J] == 0) continue;

        /* Line 815 */
        Q = 0;
        M = J;
        gosub_600();

        /* Lines 820-845 */
        for (I = 0; I <= 5; I++) {
            if (B[I] == 0) continue;

            /* Lines 825-830 */
            L = B[I] + I;
            R = 0;
            while (L > 13) {
                L = L - 14;
                R = 1;
            }

            /* Line 835 */
            if (B[L] == 0 && L != 6 && L != 13) {
                R = B[12 - L] + R;
            }

            /* Line 840 */
            if (R > Q) Q = R;
        }

        /* Line 850 */
        Q = B[13] - B[6] - Q;

        /* Lines 855-870 */
        if (C <= 8) {
            K = J;
            if (K > 6) K = K - 7;
            for (I = 0; I <= N - 1; I++) {
                double check = F[N] * 6 + K;
                double divisor = pow(6, 7 - C);
                double compare = bc_int(F[I] / divisor + 0.1);
                if (check == compare) {
                    Q = Q - 2;
                }
            }
        }

        /* Line 875 */
        for (I = 0; I <= 13; I++) {
            B[I] = G[I];
        }

        /* Line 880 */
        if (Q >= D) {
            A = J;
            D = Q;
        }
    }

    /* Line 890 */
    M = A;
    char ch[2];
    ch[0] = (char)(42 + M);
    ch[1] = '\0';
    bc_print_str(ch);
    gosub_200();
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
