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

static int A, B, C;
static int M[27][3], K[3][3], L[9][3];
static int N_arr[11];
static int E, Z, Z1, Z2, X, T, I_val, J, N, W, U, S, S1, G, Q;

static void run_game(void) {
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Title */
    bc_tab(33); bc_print_str_ln("DIGITS");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    bc_print_str_ln("THIS IS A GAME OF GUESSING.");
    bc_print_str("FOR INSTRUCTIONS, TYPE '1', ELSE TYPE '0'? ");
    E = (int)bc_input_num_default();

    if (E != 0) {
        bc_print_ln();
        bc_print_str_ln("PLEASE TAKE A PIECE OF PAPER AND WRITE DOWN");
        bc_print_str_ln("THE DIGITS '0', '1', OR '2' THIRTY TIMES AT RANDOM.");
        bc_print_str_ln("ARRANGE THEM IN THREE LINES OF TEN DIGITS EACH.");
        bc_print_str_ln("I WILL ASK FOR THEN TEN AT A TIME.");
        bc_print_str_ln("I WILL ALWAYS GUESS THEM FIRST AND THEN LOOK AT YOUR");
        bc_print_str_ln("NEXT NUMBER TO SEE IF I WAS RIGHT. BY PURE LUCK,");
        bc_print_str_ln("I OUGHT TO BE RIGHT TEN TIMES. BUT I HOPE TO DO BETTER");
        bc_print_str_ln("THAN THAT *****");
        bc_print_ln(); bc_print_ln();
    }

    /* DATA statement values */
    A = 0; B = 1; C = 3;

line_400:
    /* Initialize arrays */
    for (I_val = 0; I_val <= 26; I_val++) {
        for (J = 0; J <= 2; J++) {
            M[I_val][J] = 1;
        }
    }
    for (I_val = 0; I_val <= 2; I_val++) {
        for (J = 0; J <= 2; J++) {
            K[I_val][J] = 9;
        }
    }
    for (I_val = 0; I_val <= 8; I_val++) {
        for (J = 0; J <= 2; J++) {
            L[I_val][J] = 3;
        }
    }
    L[0][0] = 2; L[4][1] = 2; L[8][2] = 2;
    Z = 26; Z1 = 8; Z2 = 2;
    X = 0;

    for (T = 1; T <= 3; T++) {
        bc_print_ln();
line_540:
        bc_print_str("TEN NUMBERS, PLEASE? ");
        N_arr[1] = (int)bc_input_num_default();
        N_arr[2] = (int)bc_input_num_default();
        N_arr[3] = (int)bc_input_num_default();
        N_arr[4] = (int)bc_input_num_default();
        N_arr[5] = (int)bc_input_num_default();
        N_arr[6] = (int)bc_input_num_default();
        N_arr[7] = (int)bc_input_num_default();
        N_arr[8] = (int)bc_input_num_default();
        N_arr[9] = (int)bc_input_num_default();
        N_arr[10] = (int)bc_input_num_default();

        for (I_val = 1; I_val <= 10; I_val++) {
            W = N_arr[I_val] - 1;
            if (W == bc_sgn(W)) continue;
            bc_print_str_ln("ONLY USE THE DIGITS '0', '1', OR '2'.");
            bc_print_str_ln("LET'S TRY AGAIN.");
            goto line_540;
        }

        bc_print_ln();
        bc_print_str("MY GUESS");
        bc_print_str("\t");
        bc_print_str("YOUR NO.");
        bc_print_str("\t");
        bc_print_str("RESULT");
        bc_print_str("\t");
        bc_print_str_ln("NO. RIGHT");
        bc_print_ln();

        for (U = 1; U <= 10; U++) {
            N = N_arr[U];
            S = 0;
            for (J = 0; J <= 2; J++) {
                S1 = A * K[Z2][J] + B * L[Z1][J] + C * M[Z][J];
                if (S > S1) goto line_760;
                if (S < S1) goto line_740;
                if (bc_rnd() < 0.5) goto line_760;
line_740:
                S = S1;
                G = J;
line_760:
                ; /* NEXT J */
            }
            bc_print_str("  ");
            bc_print_num_semi(G);
            bc_print_str("\t   ");
            bc_print_num_comma(N_arr[U]);
            if (G == N_arr[U]) goto line_810;
            bc_print_str(" WRONG");
            bc_print_str("\t");
            bc_print_num_ln(X);
            goto line_880;
line_810:
            X = X + 1;
            bc_print_str(" RIGHT");
            bc_print_str("\t");
            bc_print_num_ln(X);
            M[Z][N] = M[Z][N] + 1;
            L[Z1][N] = L[Z1][N] + 1;
            K[Z2][N] = K[Z2][N] + 1;
            Z = Z - bc_int(Z / 9.0) * 9;
            Z = 3 * Z + N_arr[U];
line_880:
            Z1 = Z - bc_int(Z / 9.0) * 9;
            Z2 = N_arr[U];
        }
    }

    bc_print_ln();
    if (X > 10) goto line_980;
    if (X < 10) goto line_1010;
    bc_print_str_ln("I GUESSED EXACTLY 1/3 OF YOUR NUMBERS.");
    bc_print_str_ln("IT'S A TIE GAME.");
    goto line_1030;

line_980:
    bc_print_str_ln("I GUESSED MORE THAN 1/3 OF YOUR NUMBERS.");
    bc_print_str_ln("I WIN.");
    for (Q = 1; Q <= 10; Q++) {
        bc_print_str(bc_chr(7));
    }
    goto line_1030;

line_1010:
    bc_print_str_ln("I GUESSED LESS THAN 1/3 OF YOUR NUMBERS.");
    bc_print_str_ln("YOU BEAT ME.  CONGRATULATIONS *****");

line_1030:
    bc_print_ln();
    bc_print_str("DO YOU WANT TO TRY AGAIN (1 FOR YES, 0 FOR NO)? ");
    X = (int)bc_input_num_default();
    if (X == 1) goto line_400;
    bc_print_ln();
    bc_print_str_ln("THANKS FOR THE GAME.");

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
