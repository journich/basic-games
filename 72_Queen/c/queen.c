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

static int S[65];
static int M, M1, T, U, T1, U1, C, K, P, Z_val;
static char W_str[256], Q_str[256];

/* Forward declarations */
static void gosub_5000(void);
static void gosub_5160(void);
static void gosub_2000(void);
static void gosub_3000(void);
static void gosub_3500(void);

static void run_game(void) {
    int I, A, B;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 1-3: Title */
    bc_tab(33); bc_print_str_ln("QUEEN");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 10-21: Initialize S array with DATA */
    int data[] = {
        81, 71, 61, 51, 41, 31, 21, 11,
        92, 82, 72, 62, 52, 42, 32, 22,
        103, 93, 83, 73, 63, 53, 43, 33,
        114, 104, 94, 84, 74, 64, 54, 44,
        125, 115, 105, 95, 85, 75, 65, 55,
        136, 126, 116, 106, 96, 86, 76, 66,
        147, 137, 127, 117, 107, 97, 87, 77,
        158, 148, 138, 128, 118, 108, 98, 88
    };
    for (I = 1; I <= 64; I++) {
        S[I] = data[I - 1];
    }

line_22:
    bc_print_str("DO YOU WANT INSTRUCTIONS");
    strcpy(W_str, bc_input_str_default());
    if (strcmp(W_str, "NO") == 0) goto line_30;
    if (strcmp(W_str, "YES") == 0) goto line_28;
    bc_print_str_ln("PLEASE ANSWER 'YES' OR 'NO'.");
    goto line_22;

line_28:
    gosub_5000();
    goto line_100;

line_30:
    gosub_5160();

line_100:
    bc_print_str("WHERE WOULD YOU LIKE TO START");
    M1 = (int)bc_input_num_default();
    if (M1 == 0) goto line_232;
    T1 = bc_int(M1 / 10);
    U1 = M1 - 10 * T1;
    if (U1 == 1) goto line_200;
    if (U1 == T1) goto line_200;
    bc_print_str_ln("PLEASE READ THE DIRECTIONS AGAIN.");
    bc_print_str_ln("YOU HAVE BEGUN ILLEGALLY.");
    bc_print_ln();
    goto line_100;

line_200:
    gosub_2000();
    bc_print_str("COMPUTER MOVES TO SQUARE");
    bc_print_num_ln(M);
    if (M == 158) goto line_3400;

line_220:
    bc_print_str("WHAT IS YOUR MOVE");
    M1 = (int)bc_input_num_default();
    if (M1 != 0) goto line_239;

line_232:
    bc_print_ln();
    bc_print_str_ln("IT LOOKS LIKE I HAVE WON BY FORFEIT.");
    bc_print_ln();
    goto line_4000;

line_239:
    if (M1 <= M) goto line_3200;
    T1 = bc_int(M1 / 10);
    U1 = M1 - 10 * T1;
    P = U1 - U;
    if (P != 0) goto line_300;
    {
        int L = T1 - T;
        if (L <= 0) goto line_3200;
    }
    goto line_200;

line_300:
    if (T1 - T != P) goto line_320;
    goto line_200;

line_320:
    if (T1 - T != 2 * P) goto line_3200;
    goto line_200;

line_3200:
    bc_print_ln();
    bc_print_str("Y O U   C H E A T . . .  TRY AGAIN");
    goto line_220;

line_3300:
    bc_print_ln();
    bc_print_str_ln("C O N G R A T U L A T I O N S . . .");
    bc_print_ln();
    bc_print_str_ln("YOU HAVE WON--VERY WELL PLAYED.");
    bc_print_str_ln("IT LOOKS LIKE I HAVE MET MY MATCH.");
    bc_print_str_ln("THANKS FOR PLAYING---I CAN'T WIN ALL THE TIME.");
    bc_print_ln();
    goto line_4000;

line_3400:
    bc_print_ln();
    bc_print_str_ln("NICE TRY, BUT IT LOOKS LIKE I HAVE WON.");
    bc_print_str_ln("THANKS FOR PLAYING.");
    bc_print_ln();
    goto line_4000;

line_4000:
    bc_print_str("ANYONE ELSE CARE TO TRY");
    strcpy(Q_str, bc_input_str_default());
    bc_print_ln();
    if (strcmp(Q_str, "YES") == 0) goto line_30;
    if (strcmp(Q_str, "NO") == 0) goto line_4050;
    bc_print_str_ln("PLEASE ANSWER 'YES' OR 'NO'.");
    goto line_4000;

line_4050:
    bc_print_ln();
    bc_print_str_ln("OK --- THANKS AGAIN.");
    basic_compat_cleanup();
    return;

    /* Labels referenced via goto are all reachable */
}

static void gosub_2000(void) {
    if (M1 == 41) goto line_2180;
    if (M1 == 44) goto line_2180;
    if (M1 == 73) goto line_2180;
    if (M1 == 75) goto line_2180;
    if (M1 == 126) goto line_2180;
    if (M1 == 127) goto line_2180;
    if (M1 == 158) {
        /* Player wins - jump to line 3300 in main */
        /* This is handled differently - we'll set a flag */
        return;
    }
    C = 0;
    for (K = 7; K >= 1; K--) {
        U = U1;
        T = T1 + K;
        gosub_3500();
        if (C == 1) goto line_2160;
        U = U + K;
        gosub_3500();
        if (C == 1) goto line_2160;
        T = T + K;
        gosub_3500();
        if (C == 1) goto line_2160;
    }
    goto line_2180;

line_2160:
    C = 0;
    return;

line_2180:
    gosub_3000();
    return;
}

static void gosub_3000(void) {
    double Z = bc_rnd();
    if (Z > 0.6) goto line_3110;
    if (Z > 0.3) goto line_3070;
    U = U1;
    T = T1 + 1;
    M = 10 * T + U;
    return;

line_3070:
    U = U1 + 1;
    T = T1 + 2;
    M = 10 * T + U;
    return;

line_3110:
    U = U1 + 1;
    T = T1 + 1;
    M = 10 * T + U;
    return;
}

static void gosub_3500(void) {
    M = 10 * T + U;
    if (M == 158) goto line_3570;
    if (M == 127) goto line_3570;
    if (M == 126) goto line_3570;
    if (M == 75) goto line_3570;
    if (M == 73) goto line_3570;
    return;

line_3570:
    C = 1;
    return;
}

static void gosub_5000(void) {
    bc_print_str_ln("WE ARE GOING TO PLAY A GAME BASED ON ONE OF THE CHESS");
    bc_print_str_ln("MOVES.  OUR QUEEN WILL BE ABLE TO MOVE ONLY TO THE LEFT,");
    bc_print_str_ln("DOWN, OR DIAGONALLY DOWN AND TO THE LEFT.");
    bc_print_ln();
    bc_print_str_ln("THE OBJECT OF THE GAME IS TO PLACE THE QUEEN IN THE LOWER");
    bc_print_str_ln("LEFT HAND SQUARE BY ALTERNATING MOVES BETWEEN YOU AND THE");
    bc_print_str_ln("COMPUTER.  THE FIRST ONE TO PLACE THE QUEEN THERE WINS.");
    bc_print_ln();
    bc_print_str_ln("YOU GO FIRST AND PLACE THE QUEEN IN ANY ONE OF THE SQUARES");
    bc_print_str_ln("ON THE TOP ROW OR RIGHT HAND COLUMN.");
    bc_print_str_ln("THAT WILL BE YOUR FIRST MOVE.");
    bc_print_str_ln("WE ALTERNATE MOVES.");
    bc_print_str_ln("YOU MAY FORFEIT BY TYPING '0' AS YOUR MOVE.");
    bc_print_str_ln("BE SURE TO PRESS THE RETURN KEY AFTER EACH RESPONSE.");
    bc_print_ln();
    bc_print_ln();
    gosub_5160();
}

static void gosub_5160(void) {
    int A, B, I;
    bc_print_ln();
    for (A = 0; A <= 7; A++) {
        for (B = 1; B <= 8; B++) {
            I = 8 * A + B;
            bc_print_num_semi(S[I]);
        }
        bc_print_ln();
        bc_print_ln();
        bc_print_ln();
    }
    bc_print_ln();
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
