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

static const char *CARDS[53] = {
    "",  /* 0 - unused */
    "S-2", "H-2", "C-2", "D-2", "S-3", "H-3", "C-3", "D-3",
    "S-4", "H-4", "C-4", "D-4", "S-5", "H-5", "C-5", "D-5",
    "S-6", "H-6", "C-6", "D-6", "S-7", "H-7", "C-7", "D-7",
    "S-8", "H-8", "C-8", "D-8", "S-9", "H-9", "C-9", "D-9",
    "S-10", "H-10", "C-10", "D-10", "S-J", "H-J", "C-J", "D-J",
    "S-Q", "H-Q", "C-Q", "D-Q", "S-K", "H-K", "C-K", "D-K",
    "S-A", "H-A", "C-A", "D-A"
};

static int L[55];  /* Shuffled deck indices */

static void run_game(void) {
    int P, M1, M2, N1, N2, A1, B1, J, K;
    char b_str[256], v_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(33); bc_print_str_ln("WAR");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 100-120: Introduction */
    bc_print_str("THIS IS THE CARD GAME OF WAR.  EACH CARD IS GIVEN BY SUIT-#");
    bc_print_str("AS S-7 FOR SPADE 7.  ");
    bc_print_str("DO YOU WANT DIRECTIONS");
    strcpy(b_str, bc_input_str_default());

    if (strcmp(b_str, "NO") != 0 && strcmp(b_str, "YES") != 0) {
        bc_print_str("YES OR NO, PLEASE.  ");
        bc_print_str("DO YOU WANT DIRECTIONS");
        strcpy(b_str, bc_input_str_default());
    }

    if (strcmp(b_str, "YES") == 0) {
        bc_print_str_ln("THE COMPUTER GIVES YOU AND IT A 'CARD'.  THE HIGHER CARD");
        bc_print_str_ln("(NUMERICALLY) WINS.  THE GAME ENDS WHEN YOU CHOOSE NOT TO");
        bc_print_str_ln("CONTINUE OR WHEN YOU HAVE FINISHED THE PACK.");
    }

    bc_print_ln();
    bc_print_ln();

    /* Shuffle deck */
    for (int i = 1; i <= 54; i++) L[i] = 0;
    for (J = 1; J <= 52; J++) {
shuffle_again:
        L[J] = bc_int(52 * bc_rnd()) + 1;
        if (J == 1) continue;
        for (K = 1; K <= J - 1; K++) {
            if (L[K] == L[J]) goto shuffle_again;
        }
    }

    P = 0;
    A1 = 0;  /* Computer score */
    B1 = 0;  /* Player score */

line_360:
    P = P + 1;
    M1 = L[P];
    P = P + 1;
    M2 = L[P];

    bc_print_ln();
    bc_print_str("YOU: ");
    bc_print_str(CARDS[M1]);
    bc_tab(14);
    bc_print_str("COMPUTER: ");
    bc_print_str_ln(CARDS[M2]);

    N1 = bc_int((M1 - 0.5) / 4);
    N2 = bc_int((M2 - 0.5) / 4);

    if (N1 < N2) {
        A1 = A1 + 1;
        bc_print_str("THE COMPUTER WINS!!! YOU HAVE");
        bc_print_num_semi(B1);
        bc_print_str("AND THE COMPUTER HAS");
        bc_print_num_ln(A1);
    } else if (N1 > N2) {
        B1 = B1 + 1;
        bc_print_str("YOU WIN. YOU HAVE");
        bc_print_num_semi(B1);
        bc_print_str("AND THE COMPUTER HAS");
        bc_print_num_ln(A1);
    } else {
        bc_print_str_ln("TIE.  NO SCORE CHANGE.");
    }

    if (L[P + 1] == 0) {
        bc_print_ln();
        bc_print_ln();
        bc_print_str("WE HAVE RUN OUT OF CARDS.  FINAL SCORE:  YOU: ");
        bc_print_num_semi(B1);
        bc_print_str("  THE COMPUTER: ");
        bc_print_num_ln(A1);
        bc_print_ln();
        goto line_650;
    }

line_550:
    bc_print_str("DO YOU WANT TO CONTINUE");
    strcpy(v_str, bc_input_str_default());
    if (strcmp(v_str, "YES") == 0) goto line_360;
    if (strcmp(v_str, "NO") != 0) {
        bc_print_str("YES OR NO, PLEASE.  ");
        goto line_550;
    }

line_650:
    bc_print_str_ln("THANKS FOR PLAYING.  IT WAS FUN.");
    bc_print_ln();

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
