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

/* Right/correct responses */
static const char *R_str[6] = {"", "RIGHT", "CORRECT", "FINE", "GOOD!", "CHECK"};

/* Word data: 10 word groups */
/* Each group: count followed by synonyms */
static const char *word_data[] = {
    /* Group 1 - 5 words */
    "5", "FIRST", "START", "BEGINNING", "ONSET", "INITIAL",
    /* Group 2 - 5 words */
    "5", "SIMILAR", "ALIKE", "SAME", "LIKE", "RESEMBLING",
    /* Group 3 - 5 words */
    "5", "MODEL", "PATTERN", "PROTOTYPE", "STANDARD", "CRITERION",
    /* Group 4 - 5 words */
    "5", "SMALL", "INSIGNIFICANT", "LITTLE", "TINY", "MINUTE",
    /* Group 5 - 6 words */
    "6", "STOP", "HALT", "STAY", "ARREST", "CHECK", "STANDSTILL",
    /* Group 6 - 6 words */
    "6", "HOUSE", "DWELLING", "RESIDENCE", "DOMICILE", "LODGING", "HABITATION",
    /* Group 7 - 7 words */
    "7", "PIT", "HOLE", "HOLLOW", "WELL", "GULF", "CHASM", "ABYSS",
    /* Group 8 - 7 words */
    "7", "PUSH", "SHOVE", "THRUST", "PROD", "POKE", "BUTT", "PRESS",
    /* Group 9 - 6 words */
    "6", "RED", "ROUGE", "SCARLET", "CRIMSON", "FLAME", "RUBY",
    /* Group 10 - 7 words */
    "7", "PAIN", "SUFFERING", "HURT", "MISERY", "DISTRESS", "ACHE", "DISCOMFORT",
    NULL
};

/* Game state */
static int R[31];          /* Words already used (R(N1) = 1 if used) */
static int L[31];          /* Available synonyms list */
static char W_str[11][30]; /* Current word group */
static int N;              /* Total number of word groups */
static int C;              /* Counter of groups done */

/* Forward declaration */
static void run_game(void);
static void rnd_test_mode(int count);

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

static void run_game(void) {
    int N1, N2, G, G1, I, J, K;
    char A_str[256];
    int data_ptr;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-6: Title */
    bc_tab(33); bc_print_str_ln("SYNONYM");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 70: Initialize */
    C = 0;
    N = 10;  /* Total word groups */

    /* Clear used-word flags */
    for (I = 1; I <= 30; I++) {
        R[I] = 0;
    }

    /* Lines 90-145: Instructions */
    bc_print_str_ln("A SYNONYM OF A WORD MEANS ANOTHER WORD IN THE ENGLISH");
    bc_print_str("LANGUAGE WHICH HAS THE SAME OR VERY NEARLY THE SAME");
    bc_print_str_ln(" MEANING.");
    bc_print_str_ln("I CHOOSE A WORD -- YOU TYPE A SYNONYM.");
    bc_print_str_ln("IF YOU CAN'T THINK OF A SYNONYM, TYPE THE WORD 'HELP'");
    bc_print_str_ln("AND I WILL TELL YOU A SYNONYM.");
    bc_print_ln();

line_150:
    /* Line 150: RESTORE equivalent - reset data pointer */
    data_ptr = 0;
    C = C + 1;

    /* Line 160: Check if done */
    if (C > N) goto line_420;

line_170:
    /* Line 170: Pick random word group */
    N1 = bc_int(bc_rnd() * N + 1);

    /* Line 174: Check if already used */
    if (R[N1] == 1) goto line_170;

    /* Line 176: Mark as used */
    R[N1] = 1;

    /* Lines 180-230: Read word group N1 */
    data_ptr = 0;
    for (I = 1; I <= N1; I++) {
        /* Read N2 (word count) */
        N2 = atoi(word_data[data_ptr]);
        data_ptr++;
        /* Read N2 words */
        for (J = 1; J <= N2; J++) {
            strcpy(W_str[J], word_data[data_ptr]);
            data_ptr++;
        }
    }

    /* Lines 232-237: Initialize available synonyms list */
    for (J = 1; J <= N2; J++) {
        L[J] = J;
    }
    L[0] = N2;  /* L(0) = count of available words */
    G = 1;      /* G = current word to guess (first word of group) */
    bc_print_ln();

    /* Line 237: Remove G from list and print prompt */
    L[G] = L[L[0]];
    L[0] = N2 - 1;
    bc_print_ln();

line_240:
    /* Line 240: Ask for synonym */
    bc_print_str("     WHAT IS A SYNONYM OF ");
    bc_print_str(W_str[G]);
    strcpy(A_str, bc_input_str_default());

    /* Line 250: Check for HELP */
    if (strcmp(A_str, "HELP") == 0) goto line_340;

    /* Lines 260-290: Check if answer is correct */
    for (K = 1; K <= N2; K++) {
        if (G == K) continue;  /* Skip the word itself */
        if (strcmp(A_str, W_str[K]) == 0) goto line_320;
    }

    /* Line 300: Wrong answer */
    bc_print_str_ln("     TRY AGAIN.");
    goto line_240;

line_320:
    /* Line 320: Correct! */
    {
        int r_idx = bc_int(bc_rnd() * 5 + 1);
        bc_print_str_ln(R_str[r_idx]);
    }
    goto line_150;

line_340:
    /* Lines 340-370: HELP - give a synonym */
    G1 = bc_int(bc_rnd() * L[0] + 1);
    bc_print_str("**** A SYNONYM OF ");
    bc_print_str(W_str[G]);
    bc_print_str(" IS ");
    bc_print_str(W_str[L[G1]]);
    bc_print_str_ln(".");
    bc_print_ln();

    /* Line 370: Remove this synonym from available list */
    L[G1] = L[L[0]];
    L[0] = L[0] - 1;
    goto line_240;

line_420:
    /* Lines 420: Done */
    bc_print_ln();
    bc_print_str_ln("SYNONYM DRILL COMPLETED.");

    basic_compat_cleanup();
}

static void rnd_test_mode(int count) {
    basic_compat_init(72);
    for (int i = 0; i < count; i++) {
        bc_print_num_ln(bc_rnd());
    }
    basic_compat_cleanup();
}
