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

/* Character data: character, then 7 row values */
typedef struct {
    char ch;
    int rows[7];
} CharData;

static CharData char_data[] = {
    {' ', {0, 0, 0, 0, 0, 0, 0}},
    {'A', {505, 37, 35, 34, 35, 37, 505}},
    {'G', {125, 131, 258, 258, 290, 163, 101}},
    {'E', {512, 274, 274, 274, 274, 258, 258}},
    {'T', {2, 2, 2, 512, 2, 2, 2}},
    {'W', {256, 257, 129, 65, 129, 257, 256}},
    {'L', {512, 257, 257, 257, 257, 257, 257}},
    {'S', {69, 139, 274, 274, 274, 163, 69}},
    {'O', {125, 131, 258, 258, 258, 131, 125}},
    {'N', {512, 7, 9, 17, 33, 193, 512}},
    {'F', {512, 18, 18, 18, 18, 2, 2}},
    {'K', {512, 17, 17, 41, 69, 131, 258}},
    {'B', {512, 274, 274, 274, 274, 274, 239}},
    {'D', {512, 258, 258, 258, 258, 131, 125}},
    {'H', {512, 17, 17, 17, 17, 17, 512}},
    {'M', {512, 7, 13, 25, 13, 7, 512}},
    {'?', {5, 3, 2, 354, 18, 11, 5}},
    {'U', {128, 129, 257, 257, 257, 129, 128}},
    {'R', {512, 18, 18, 50, 82, 146, 271}},
    {'P', {512, 18, 18, 18, 18, 18, 15}},
    {'Q', {125, 131, 258, 258, 322, 131, 381}},
    {'Y', {8, 9, 17, 481, 17, 9, 8}},
    {'V', {64, 65, 129, 257, 129, 65, 64}},
    {'X', {388, 69, 41, 17, 41, 69, 388}},
    {'Z', {386, 322, 290, 274, 266, 262, 260}},
    {'I', {258, 258, 258, 512, 258, 258, 258}},
    {'C', {125, 131, 258, 258, 258, 131, 69}},
    {'J', {65, 129, 257, 257, 257, 129, 128}},
    {'1', {0, 0, 261, 259, 512, 257, 257}},
    {'2', {261, 387, 322, 290, 274, 267, 261}},
    {'*', {69, 41, 17, 512, 17, 41, 69}},
    {'3', {66, 130, 258, 274, 266, 150, 100}},
    {'4', {33, 49, 41, 37, 35, 512, 33}},
    {'5', {160, 274, 274, 274, 274, 274, 226}},
    {'6', {194, 291, 293, 297, 305, 289, 193}},
    {'7', {258, 130, 66, 34, 18, 10, 8}},
    {'8', {69, 171, 274, 274, 274, 171, 69}},
    {'9', {263, 138, 74, 42, 26, 10, 7}},
    {'=', {41, 41, 41, 41, 41, 41, 41}},
    {'!', {1, 1, 1, 384, 1, 1, 1}},
    {'0', {57, 69, 131, 258, 131, 69, 57}},
    {'.', {1, 1, 129, 449, 129, 1, 1}},
    {'\0', {0, 0, 0, 0, 0, 0, 0}}  /* End marker */
};

static int X, Y, G1;
static char L_str[256], M_str[256], A_str[256], O_str[256];
static int S[8], J[10], F[8];

static void run_game(void) {
    int T, O, U, K, B, I, I1, T1, H;
    char P_str[2], S_str[2], X_str[256];
    int found;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-23: Get parameters */
    /* INPUT "HORIZONTAL";X */
    X = (int)bc_input_num("HORIZONTAL");

    /* INPUT "VERTICAL";Y */
    Y = (int)bc_input_num("VERTICAL");

    /* INPUT "CENTERED";L$ */
    strcpy(L_str, bc_input_str("CENTERED"));

    /* Line 22 */
    G1 = 0;
    if (strlen(L_str) > 0 && L_str[0] > 'P') G1 = 1;

    /* INPUT "CHARACTER...";M$ */
    strcpy(M_str, bc_input_str("CHARACTER (TYPE 'ALL' IF YOU WANT CHARACTER BEING PRINTED)"));

    /* Lines 29-30: PRINT "STATEMENT"; then INPUT A$ */
    bc_print_str("STATEMENT");
    strcpy(A_str, bc_input_str_default());

    /* Line 35: INPUT "SET PAGE";O$ */
    strcpy(O_str, bc_input_str("SET PAGE"));

    /* Line 70: Loop through each character in statement */
    for (T = 0; T < (int)strlen(A_str); T++) {
        P_str[0] = A_str[T];
        P_str[1] = '\0';

        /* Line 96: Check for space */
        if (P_str[0] == ' ') {
            /* Line 812: Print blank lines for space */
            for (H = 1; H <= 7 * X; H++) {
                bc_print_ln();
            }
            goto line_800;
        }

        /* Lines 90-100: Search for character in data */
        found = 0;
        for (O = 0; char_data[O].ch != '\0'; O++) {
            if (P_str[0] == char_data[O].ch) {
                /* Copy row data */
                for (int r = 0; r < 7; r++) {
                    S[r + 1] = char_data[O].rows[r];
                }
                S_str[0] = char_data[O].ch;
                S_str[1] = '\0';
                found = 1;
                break;
            }
        }

        if (!found) goto line_800;

        /* Line 200-202: Set character to print */
        strcpy(X_str, M_str);
        if (strcmp(M_str, "ALL") == 0) {
            strcpy(X_str, S_str);
        }

        /* Lines 205-700: Process each of 7 rows */
        for (U = 1; U <= 7; U++) {
            /* Lines 210-280: Decode row bitmap */
            for (K = 8; K >= 0; K--) {
                int power = 1 << K;  /* 2^K */
                if (power < S[U]) {
                    J[9 - K] = 1;
                    S[U] = S[U] - power;
                    if (S[U] == 1) {
                        F[U] = 9 - K;
                        goto line_445;
                    }
                } else {
                    J[9 - K] = 0;
                }
            }
            F[U] = 9;

line_445:
            /* Lines 445-630: Print row multiple times */
            for (T1 = 1; T1 <= X; T1++) {
                /* Line 447: Tab for centering */
                if (G1 && strlen(X_str) > 0) {
                    int tab_pos = (int)((63 - 4.5 * Y) * G1 / strlen(X_str) + 1);
                    if (tab_pos > 0) bc_tab(tab_pos);
                }

                /* Lines 450-600: Print each column */
                for (B = 1; B <= F[U]; B++) {
                    if (J[B] == 0) {
                        /* Lines 500-530: Print spaces */
                        for (I = 1; I <= Y; I++) {
                            for (I1 = 1; I1 <= (int)strlen(X_str); I1++) {
                                bc_print_str(" ");
                            }
                        }
                    } else {
                        /* Lines 460-465: Print character */
                        for (I = 1; I <= Y; I++) {
                            bc_print_str(X_str);
                        }
                    }
                }

                /* Line 620 */
                bc_print_ln();
            }
        }

        /* Line 750: Print blank lines between characters */
        for (H = 1; H <= 2 * X; H++) {
            bc_print_ln();
        }

line_800:
        ; /* Next character */
    }

    /* Line 806: Print trailing blank lines */
    for (H = 1; H <= 75; H++) {
        bc_print_ln();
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
