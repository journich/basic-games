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

static char A_str[201][256];
static int N, K;
static char A_input[256], V_str[256], X_str[256], C_str[256];
static char Q_str[256], T_str[256], B_str[256];

/* Forward declarations */
static void gosub_390(void);

static void run_game(void) {
    int I, Z, X, Y, Z1;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(32); bc_print_str_ln("ANIMAL");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 40-60: Instructions */
    bc_print_str_ln("PLAY 'GUESS THE ANIMAL'");
    bc_print_ln();
    bc_print_str_ln("THINK OF AN ANIMAL AND THE COMPUTER WILL TRY TO GUESS IT.");
    bc_print_ln();

    /* Lines 80-100: Initialize from DATA */
    strcpy(A_str[0], "4");
    strcpy(A_str[1], "\\QDOES IT SWIM\\Y2\\N3\\");
    strcpy(A_str[2], "\\AFISH");
    strcpy(A_str[3], "\\ABIRD");

    /* Line 110 */
    N = (int)bc_val(A_str[0]);

line_120:
    /* Line 130 */
    bc_print_str("ARE YOU THINKING OF AN ANIMAL? ");
    strcpy(A_input, bc_input_str_default());

    /* Line 140: Check for LIST command */
    if (strcmp(A_input, "LIST") == 0) goto line_600;

    /* Line 150: Check for Y answer */
    if (strlen(A_input) == 0 || A_input[0] != 'Y') goto line_120;

    /* Line 160 */
    K = 1;

line_170:
    /* Line 170: Call subroutine */
    gosub_390();

    /* Line 180: Check for empty */
    if (strlen(A_str[K]) == 0) goto line_999;

    /* Line 190: Check if question (starts with \Q) */
    if (A_str[K][0] == '\\' && A_str[K][1] == 'Q') goto line_170;

    /* Line 200-210: Ask if it's this animal */
    bc_print_str("IS IT A ");
    /* Print from position 2 onwards (skip \A) */
    for (Z = 2; Z < (int)strlen(A_str[K]); Z++) {
        char ch[2] = {A_str[K][Z], '\0'};
        bc_print_str(ch);
    }
    bc_print_str("? ");
    strcpy(A_input, bc_input_str_default());

    /* Line 220: Get first character */
    if (strlen(A_input) > 0) {
        A_input[1] = '\0';
    }

    /* Line 230: If yes, try another */
    if (A_input[0] == 'Y') {
        bc_print_str_ln("WHY NOT TRY ANOTHER ANIMAL?");
        goto line_120;
    }

    /* Line 240: Ask what animal they were thinking of */
    bc_print_str("THE ANIMAL YOU WERE THINKING OF WAS A ? ");
    strcpy(V_str, bc_input_str_default());

    /* Lines 250-270: Ask for distinguishing question */
    bc_print_str("PLEASE TYPE IN A QUESTION THAT WOULD DISTINGUISH A\n");
    bc_print_str(V_str);
    bc_print_str(" FROM A ");
    /* Print animal name from A_str[K] (skip \A) */
    for (Z = 2; Z < (int)strlen(A_str[K]); Z++) {
        char ch[2] = {A_str[K][Z], '\0'};
        bc_print_str(ch);
    }
    bc_print_ln();
    bc_print_str("? ");
    strcpy(X_str, bc_input_str_default());

line_280:
    /* Lines 280-290: Ask what answer for new animal */
    bc_print_str("FOR A ");
    bc_print_str(V_str);
    bc_print_str(" THE ANSWER WOULD BE ? ");
    strcpy(A_input, bc_input_str_default());

    /* Lines 300-320: Validate answer */
    if (strlen(A_input) > 0) {
        A_input[1] = '\0';
    }
    if (A_input[0] != 'Y' && A_input[0] != 'N') goto line_280;

    if (A_input[0] == 'Y') {
        strcpy(B_str, "N");
    }
    if (A_input[0] == 'N') {
        strcpy(B_str, "Y");
    }

    /* Lines 330-370: Update knowledge base */
    Z1 = (int)bc_val(A_str[0]);
    sprintf(A_str[0], "%d", Z1 + 2);

    /* A$(Z1) = A$(K) - copy the old answer */
    strcpy(A_str[Z1], A_str[K]);

    /* A$(Z1+1) = "\A" + V$ - new animal */
    sprintf(A_str[Z1 + 1], "\\A%s", V_str);

    /* A$(K) = "\Q" + X$ + "\" + A$ + STR$(Z1+1) + "\" + B$ + STR$(Z1) + "\" */
    sprintf(A_str[K], "\\Q%s\\%c%d\\%s%d\\", X_str, A_input[0], Z1 + 1, B_str, Z1);

    /* Line 380 */
    goto line_120;

line_600:
    /* Lines 600-680: List all known animals */
    bc_print_ln();
    bc_print_str_ln("ANIMALS I ALREADY KNOW ARE:");
    X = 0;
    for (I = 1; I <= 200; I++) {
        /* Line 620: Check if animal (starts with \A) */
        if (strlen(A_str[I]) < 2) continue;
        if (A_str[I][0] != '\\' || A_str[I][1] != 'A') continue;

        /* Line 624: Tab based on column */
        bc_tab(15 * X);

        /* Lines 630-640: Print animal name (skip \A) */
        for (Z = 2; Z < (int)strlen(A_str[I]); Z++) {
            if (A_str[I][Z] == '\\') break;
            char ch[2] = {A_str[I][Z], '\0'};
            bc_print_str(ch);
        }

        /* Line 645: Move to next column */
        X = X + 1;
        if (X == 4) {
            X = 0;
            bc_print_ln();
        }
    }
    bc_print_ln();
    bc_print_ln();
    goto line_120;

line_999:
    basic_compat_cleanup();
}

static void gosub_390(void) {
    int Z, X, Y;
    char ch;

    /* Line 400 */
    strcpy(Q_str, A_str[K]);

    /* Lines 410-415: Print question (from char 2 until \) */
    for (Z = 2; Z < (int)strlen(Q_str); Z++) {
        if (Q_str[Z] == '\\') break;
        char ch_str[2] = {Q_str[Z], '\0'};
        bc_print_str(ch_str);
    }

    /* Line 420: Get answer */
    bc_print_str("? ");
    strcpy(C_str, bc_input_str_default());

    /* Lines 430-440: Validate */
    if (strlen(C_str) > 0) {
        C_str[1] = '\0';
    }
    if (C_str[0] != 'Y' && C_str[0] != 'N') {
        /* Invalid - restart question at line 410 */
        for (Z = 2; Z < (int)strlen(Q_str); Z++) {
            if (Q_str[Z] == '\\') break;
            char ch_str[2] = {Q_str[Z], '\0'};
            bc_print_str(ch_str);
        }
        bc_print_str("? ");
        strcpy(C_str, bc_input_str_default());
        if (strlen(C_str) > 0) C_str[1] = '\0';
    }

    /* Lines 450-470: Find matching answer in string */
    sprintf(T_str, "\\%c", C_str[0]);

    X = -1;
    for (int i = 2; i < (int)strlen(Q_str) - 1; i++) {
        if (Q_str[i] == T_str[0] && Q_str[i + 1] == T_str[1]) {
            X = i;
            break;
        }
    }

    if (X < 0) {
        return; /* Error - shouldn't happen */
    }

    /* Lines 480-500: Find end of number */
    Y = -1;
    for (int i = X + 1; i < (int)strlen(Q_str); i++) {
        if (Q_str[i] == '\\') {
            Y = i;
            break;
        }
    }

    if (Y < 0) {
        return; /* Error - shouldn't happen */
    }

    /* Line 510: Extract number - K = VAL(MID$(Q$, X+2, Y-X-2)) */
    char num_str[32];
    int len = Y - X - 2;
    strncpy(num_str, Q_str + X + 2, len);
    num_str[len] = '\0';
    K = (int)bc_val(num_str);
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
