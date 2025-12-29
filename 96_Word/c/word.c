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

static const char *WORDS[] = {
    "DINKY", "SMOKE", "WATER", "GRASS", "TRAIN", "MIGHT", "FIRST",
    "CANDY", "CHAMP", "WOULD", "CLUMP", "DOPEY"
};
static const int NUM_WORDS = 12;

static void run_game(void) {
    int S[8], A[8], L[8], P[8];
    char s_str[32], l_str[256], a_str[256], p_str[256], q_str[256];
    int N, C, I, G, M, Q, J, K;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-4: Title */
    bc_tab(33); bc_print_str_ln("WORD");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 10-15 */
    bc_print_str_ln("I AM THINKING OF A WORD -- YOU GUESS IT.  I WILL GIVE YOU");
    bc_print_str_ln("CLUES TO HELP YOU GET IT.  GOOD LUCK!!");
    bc_print_ln();
    bc_print_ln();

line_30:
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("YOU ARE STARTING A NEW GAME...");

    /* Lines 40-80: Pick random word */
    N = NUM_WORDS;
    C = bc_int(bc_rnd() * N + 1);
    strcpy(s_str, WORDS[C - 1]);

    G = 0;
    S[0] = (int)strlen(s_str);
    for (I = 1; I <= (int)strlen(s_str); I++) {
        S[I] = (int)s_str[I - 1];
    }

    /* Lines 110-130: Initialize A array */
    for (I = 1; I <= 5; I++) {
        A[I] = 45;  /* '-' */
    }

    /* Lines 140-146: Initialize P array */
    for (J = 1; J <= 5; J++) {
        P[J] = 0;
    }

line_150:
    bc_print_str("GUESS A FIVE LETTER WORD");
    strcpy(l_str, bc_input_str_default());
    G = G + 1;

    /* Line 172: Check if guessed correctly */
    if (strcmp(s_str, l_str) == 0) goto line_500;

    /* Line 173: Initialize P array */
    for (I = 1; I <= 7; I++) {
        P[I] = 0;
    }

    /* Line 175-180 */
    L[0] = (int)strlen(l_str);
    for (I = 1; I <= (int)strlen(l_str); I++) {
        L[I] = (int)l_str[I - 1];
    }

    /* Line 190: Check for '?' */
    if (L[1] == 63) goto line_300;

    /* Line 200: Check length */
    if (L[0] != 5) goto line_400;

    /* Lines 205-265: Match letters */
    M = 0;
    Q = 1;
    for (I = 1; I <= 5; I++) {
        for (J = 1; J <= 5; J++) {
            if (S[I] != L[J]) goto line_260;
            P[Q] = L[J];
            Q = Q + 1;
            if (I != J) goto line_250;
            A[J] = L[J];
        line_250:
            M = M + 1;
        line_260:;
        }
    }

    A[0] = 5;
    P[0] = M;

    /* Build A$ */
    a_str[0] = '\0';
    for (I = 1; I <= A[0]; I++) {
        char ch[2] = {(char)A[I], '\0'};
        strcat(a_str, ch);
    }

    /* Build P$ */
    p_str[0] = '\0';
    for (I = 1; I <= P[0]; I++) {
        char ch[2] = {(char)P[I], '\0'};
        strcat(p_str, ch);
    }

    /* Lines 280-290 */
    bc_print_str("THERE WERE");
    bc_print_num_semi(M);
    bc_print_str("MATCHES AND THE COMMON LETTERS WERE...");
    bc_print_str_ln(p_str);

    bc_print_str("FROM THE EXACT LETTER MATCHES, YOU KNOW................");
    bc_print_str_ln(a_str);

    /* Line 286 */
    if (strcmp(a_str, s_str) == 0) goto line_500;

    /* Lines 287-289 */
    if (M > 1) goto line_289;
    bc_print_ln();
    bc_print_str_ln("IF YOU GIVE UP, TYPE '?' FOR YOUR NEXT GUESS.");

line_289:
    bc_print_ln();
    goto line_150;

line_300:
    /* Build S$ from S array */
    s_str[0] = '\0';
    for (I = 1; I <= 7 && S[I] != 0; I++) {
        char ch[2] = {(char)S[I], '\0'};
        strcat(s_str, ch);
    }
    bc_print_str("THE SECRET WORD IS ");
    bc_print_str_ln(s_str);
    bc_print_ln();
    goto line_30;

line_400:
    bc_print_str_ln("YOU MUST GUESS A 5 LETTER WORD.  START AGAIN.");
    bc_print_ln();
    G = G - 1;
    goto line_150;

line_500:
    bc_print_str("YOU HAVE GUESSED THE WORD.  IT TOOK");
    bc_print_num_semi(G);
    bc_print_str_ln("GUESSES!");
    bc_print_ln();
    bc_print_str("WANT TO PLAY AGAIN");
    strcpy(q_str, bc_input_str_default());
    if (strcmp(q_str, "YES") == 0) goto line_30;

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
