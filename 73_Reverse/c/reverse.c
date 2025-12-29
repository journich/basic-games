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

static int A[21];  /* Number list (1-indexed) */
static int N = 9;  /* Number of numbers */

static void print_rules(void) {
    bc_print_ln();
    bc_print_str_ln("THIS IS THE GAME OF 'REVERSE'.  TO WIN, ALL YOU HAVE");
    bc_print_str("TO DO IS ARRANGE A LIST OF NUMBERS (1 THROUGH");
    bc_print_num_semi(N);
    bc_print_str_ln(")");
    bc_print_str_ln("IN NUMERICAL ORDER FROM LEFT TO RIGHT.  TO MOVE, YOU");
    bc_print_str_ln("TELL ME HOW MANY NUMBERS (COUNTING FROM THE LEFT) TO");
    bc_print_str_ln("REVERSE.  FOR EXAMPLE, IF THE CURRENT LIST IS:");
    bc_print_ln();
    bc_print_str_ln("2 3 4 5 1 6 7 8 9");
    bc_print_ln();
    bc_print_str_ln("AND YOU REVERSE 4, THE RESULT WILL BE:");
    bc_print_ln();
    bc_print_str_ln("5 4 3 2 1 6 7 8 9");
    bc_print_ln();
    bc_print_str_ln("NOW IF YOU REVERSE 5, YOU WIN!");
    bc_print_ln();
    bc_print_str_ln("1 2 3 4 5 6 7 8 9");
    bc_print_ln();
    bc_print_str_ln("NO DOUBT YOU WILL LIKE THIS GAME, BUT");
    bc_print_str_ln("IF YOU WANT TO QUIT, REVERSE 0 (ZERO).");
    bc_print_ln();
}

static void print_list(void) {
    bc_print_ln();
    for (int K = 1; K <= N; K++) {
        bc_print_num_semi(A[K]);
    }
    bc_print_ln();
    bc_print_ln();
}

static void run_game(void) {
    int K, J, R, T, Z;
    char a_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(32); bc_print_str_ln("REVERSE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 100 */
    bc_print_str_ln("REVERSE -- A GAME OF SKILL");
    bc_print_ln();

    /* Lines 160-190: Ask for rules */
    bc_print_str("DO YOU WANT THE RULES");
    strcpy(a_str, bc_input_str_default());
    if (strcmp(a_str, "NO") != 0) {
        print_rules();
    }

line_210:
    /* Lines 210-260: Generate random list with unique numbers */
    A[1] = bc_int((N - 1) * bc_rnd() + 2);
    for (K = 2; K <= N; K++) {
line_230:
        A[K] = bc_int(N * bc_rnd() + 1);
        for (J = 1; J <= K - 1; J++) {
            if (A[K] == A[J]) goto line_230;
        }
    }

    /* Lines 290-320: Print starting list */
    bc_print_ln();
    bc_print_str_ln("HERE WE GO ... THE LIST IS:");
    T = 0;
    print_list();

line_330:
    /* Lines 330-350: Get player's move */
    bc_print_str("HOW MANY SHALL I REVERSE");
    R = (int)bc_input_num_default();

    if (R == 0) goto line_520;

    /* Lines 360-370: Validate move */
    if (R > N) {
        bc_print_str("OOPS! TOO MANY! I CAN REVERSE AT MOST");
        bc_print_num_ln(N);
        goto line_330;
    }

    /* Line 390: Increment move counter */
    T = T + 1;

    /* Lines 410-450: Reverse first R numbers */
    for (K = 1; K <= bc_int(R / 2); K++) {
        Z = A[K];
        A[K] = A[R - K + 1];
        A[R - K + 1] = Z;
    }

    /* Line 460: Print new list */
    print_list();

    /* Lines 480-500: Check for win */
    for (K = 1; K <= N; K++) {
        if (A[K] != K) goto line_330;
    }

    /* Line 510: Winner! */
    bc_print_str("YOU WON IT IN");
    bc_print_num_semi(T);
    bc_print_str_ln("MOVES!!!");
    bc_print_ln();

line_520:
    /* Lines 520-560: Play again? */
    bc_print_ln();
    bc_print_str("TRY AGAIN (YES OR NO)");
    strcpy(a_str, bc_input_str_default());
    if (strcmp(a_str, "YES") == 0) goto line_210;

    bc_print_ln();
    bc_print_str_ln("O.K. HOPE YOU HAD FUN!!");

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
