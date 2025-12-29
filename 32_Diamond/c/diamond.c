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
    int R, Q, L, X, Y, Z, N, M, C, A;
    char A_str[] = "CC";

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Title */
    bc_tab(33); bc_print_str_ln("DIAMOND");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    bc_print_str_ln("FOR A PRETTY DIAMOND PATTERN,");
    bc_print_str("TYPE IN AN ODD NUMBER BETWEEN 5 AND 21? ");
    R = (int)bc_input_num_default();
    bc_print_ln();

    Q = bc_int(60.0 / R);

    for (L = 1; L <= Q; L++) {
        X = 1;
        Y = R;
        Z = 2;

line_20:
        for (N = X; (Z > 0) ? (N <= Y) : (N >= Y); N += Z) {
            bc_tab((R - N) / 2);
            for (M = 1; M <= Q; M++) {
                C = 1;
                for (A = 1; A <= N; A++) {
                    if (C > (int)strlen(A_str)) {
                        bc_print_str("!");
                        goto line_50;
                    }
                    /* MID$ is 1-indexed, so C-1 for C array */
                    char ch[2];
                    ch[0] = A_str[C - 1];
                    ch[1] = '\0';
                    bc_print_str(ch);
                    C = C + 1;
line_50:
                    ; /* NEXT A */
                }
                if (M == Q) goto line_60;
                bc_tab(R * M + (R - N) / 2);
            }
line_60:
            bc_print_ln();
        }

        if (X != 1) goto line_95;
        X = R - 2;
        Y = 1;
        Z = -2;
        goto line_20;
line_95:
        ; /* NEXT L */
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
