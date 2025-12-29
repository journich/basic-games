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

static int B[101], C_arr[101], T_arr[101], X_arr[39];
static int A[51];
static double P_val, D;
static char D_str[256], E_str[256], Y_str[256], B_str[256], M_str[256], A_str[256];

/* Red numbers on the roulette wheel */
static int red_numbers[] = {1, 3, 5, 7, 9, 12, 14, 16, 18, 19, 21, 23, 25, 27, 30, 32, 34, 36};

static int is_red(int s) {
    for (int i = 0; i < 18; i++) {
        if (red_numbers[i] == s) return 1;
    }
    return 0;
}

static void run_game(void) {
    int I, I1, Y, C, S, R, X_val, Z;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(32); bc_print_str_ln("ROULETTE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 40-50: Get date */
    bc_print_str("ENTER THE CURRENT DATE (AS IN 'JANUARY 23, 1979') -");
    strcpy(D_str, bc_input_str_default());
    strcpy(E_str, bc_input_str_default());

    /* Lines 1020-1050: Welcome and instructions */
    bc_print_str_ln("WELCOME TO THE ROULETTE TABLE");
    bc_print_ln();
    bc_print_str("DO YOU WANT INSTRUCTIONS");
    strcpy(Y_str, bc_input_str_default());
    if (strlen(Y_str) > 0 && Y_str[0] == 'N') goto line_1550;

    bc_print_ln();
    bc_print_str_ln("THIS IS THE BETTING LAYOUT");
    bc_print_str_ln("  (*=RED)");
    bc_print_ln();
    bc_print_str_ln(" 1*    2     3*");
    bc_print_str_ln(" 4     5*    6 ");
    bc_print_str_ln(" 7*    8     9*");
    bc_print_str_ln("10    11    12*");
    bc_print_str_ln("---------------");
    bc_print_str_ln("13    14*   15 ");
    bc_print_str_ln("16*   17    18*");
    bc_print_str_ln("19*   20    21*");
    bc_print_str_ln("22    23*   24 ");
    bc_print_str_ln("---------------");
    bc_print_str_ln("25*   26    27*");
    bc_print_str_ln("28    29    30*");
    bc_print_str_ln("31    32*   33 ");
    bc_print_str_ln("34*   35    36*");
    bc_print_str_ln("---------------");
    bc_print_str_ln("    00    0    ");
    bc_print_ln();
    bc_print_str_ln("TYPES OF BETS");
    bc_print_ln();
    bc_print_str_ln("THE NUMBERS 1 TO 36 SIGNIFY A STRAIGHT BET");
    bc_print_str_ln("ON THAT NUMBER.");
    bc_print_str_ln("THESE PAY OFF 35:1");
    bc_print_ln();
    bc_print_str_ln("THE 2:1 BETS ARE:");
    bc_print_str_ln(" 37) 1-12     40) FIRST COLUMN");
    bc_print_str_ln(" 38) 13-24    41) SECOND COLUMN");
    bc_print_str_ln(" 39) 25-36    42) THIRD COLUMN");
    bc_print_ln();
    bc_print_str_ln("THE EVEN MONEY BETS ARE:");
    bc_print_str_ln(" 43) 1-18     46) ODD");
    bc_print_str_ln(" 44) 19-36    47) RED");
    bc_print_str_ln(" 45) EVEN     48) BLACK");
    bc_print_ln();
    bc_print_str_ln(" 49)0 AND 50)00 PAY OFF 35:1");
    bc_print_str_ln(" NOTE: 0 AND 00 DO NOT COUNT UNDER ANY");
    bc_print_str_ln("       BETS EXCEPT THEIR OWN.");
    bc_print_ln();
    bc_print_str_ln("WHEN I ASK FOR EACH BET, TYPE THE NUMBER");
    bc_print_str_ln("AND THE AMOUNT, SEPARATED BY A COMMA.");
    bc_print_str_ln("FOR EXAMPLE: TO BET $500 ON BLACK, TYPE 48,500");
    bc_print_str_ln("WHEN I ASK FOR A BET.");
    bc_print_ln();
    bc_print_str_ln("THE MINIMUM BET IS $5, THE MAXIMUM IS $500.");
    bc_print_ln();

line_1550:
    /* Initialize arrays */
    for (I = 1; I <= 38; I++) X_arr[I] = 0;
    P_val = 1000;
    D = 100000.0;

line_1630:
    bc_print_str("HOW MANY BETS");
    Y = (int)bc_input_num_default();
    if (Y < 1 || Y != bc_int(Y)) goto line_1630;

    for (I = 1; I <= 50; I++) A[I] = 0;

    for (C = 1; C <= Y; C++) {
line_1680:
        bc_print_str("NUMBER");
        bc_print_num_semi(C);
        X_val = (int)bc_input_num_default();
        Z = (int)bc_input_num_default();
        B[C] = Z;
        T_arr[C] = X_val;
        if (X_val < 1 || X_val > 50 || X_val != bc_int(X_val)) goto line_1680;
        if (Z < 1 || Z != bc_int(Z)) goto line_1680;
        if (Z < 5 || Z > 500) goto line_1680;
        if (A[X_val] == 0) goto line_1780;
        bc_print_str_ln("YOU MADE THAT BET ONCE ALREADY,DUM-DUM");
        goto line_1680;
line_1780:
        A[X_val] = 1;
    }

    bc_print_str_ln("SPINNING");
    bc_print_ln();
    bc_print_ln();

line_1830:
    S = bc_int(bc_rnd() * 100);
    if (S == 0 || S > 38) goto line_1830;

    X_arr[S] = X_arr[S] + 1;

    if (S < 37) goto line_1920;
    if (S == 37) goto line_1900;
    bc_print_str_ln("00");
    goto line_2020;

line_1900:
    bc_print_str_ln("0");
    goto line_2020;

line_1920:
    if (is_red(S)) {
        strcpy(A_str, "RED");
    } else {
        strcpy(A_str, "BLACK");
    }
    bc_print_num_semi(S);
    bc_print_str_ln(A_str);

line_2020:
    bc_print_ln();

    for (C = 1; C <= Y; C++) {
        if (T_arr[C] < 37) goto line_2710;

        switch (T_arr[C] - 36) {
            case 1: goto line_2090;
            case 2: goto line_2190;
            case 3: goto line_2220;
            case 4: goto line_2250;
            case 5: goto line_2300;
            case 6: goto line_2350;
            case 7: goto line_2400;
            case 8: goto line_2470;
            case 9: goto line_2500;
        }
        switch (T_arr[C] - 45) {
            case 1: goto line_2530;
            case 2: goto line_2560;
            case 3: goto line_2630;
        }
        goto line_2710;

line_2090: /* 1-12 (37) 2:1 */
        if (S <= 12) goto line_2150;
        goto line_2110;

line_2190: /* 13-24 (38) 2:1 */
        if (S > 12 && S < 25) goto line_2150;
        goto line_2110;

line_2220: /* 25-36 (39) 2:1 */
        if (S > 24 && S < 37) goto line_2150;
        goto line_2110;

line_2250: /* First column (40) 2:1 */
        for (I = 1; I <= 34; I += 3) {
            if (S == I) goto line_2150;
        }
        goto line_2110;

line_2300: /* Second column (41) 2:1 */
        for (I = 2; I <= 35; I += 3) {
            if (S == I) goto line_2150;
        }
        goto line_2110;

line_2350: /* Third column (42) 2:1 */
        for (I = 3; I <= 36; I += 3) {
            if (S == I) goto line_2150;
        }
        goto line_2110;

line_2400: /* 1-18 (43) 1:1 */
        if (S < 19) goto line_2430;
        goto line_2110;

line_2470: /* 19-36 (44) 1:1 */
        if (S < 37 && S > 18) goto line_2430;
        goto line_2110;

line_2500: /* Even (45) 1:1 */
        if (S % 2 == 0 && S < 37) goto line_2430;
        goto line_2110;

line_2530: /* Odd (46) 1:1 */
        if (S % 2 != 0 && S < 37) goto line_2430;
        goto line_2110;

line_2560: /* Red (47) 1:1 */
        if (is_red(S)) goto line_2430;
        goto line_2110;

line_2630: /* Black (48) 1:1 */
        if (is_red(S)) goto line_2110;
        if (S > 36) goto line_2110;
        goto line_2430;

line_2710: /* 1-36, 0, 00 (1-36, 49, 50) 35:1 */
        if (T_arr[C] < 49) goto line_2760;
        if (T_arr[C] == 49 && S == 37) goto line_2780;
        if (T_arr[C] == 50 && S == 38) goto line_2780;
        goto line_2110;

line_2760:
        if (T_arr[C] == S) goto line_2780;
        goto line_2110;

line_2110: /* Lose */
        bc_print_str("YOU LOSE");
        bc_print_num_semi(B[C]);
        bc_print_str("DOLLARS ON BET");
        bc_print_num_ln(C);
        D = D + B[C];
        P_val = P_val - B[C];
        goto line_2810;

line_2150: /* Win 2:1 */
        bc_print_str("YOU WIN");
        bc_print_num_semi(B[C] * 2);
        bc_print_str("DOLLARS ON BET");
        bc_print_num_ln(C);
        D = D - B[C] * 2;
        P_val = P_val + B[C] * 2;
        goto line_2810;

line_2430: /* Win 1:1 */
        bc_print_str("YOU WIN");
        bc_print_num_semi(B[C]);
        bc_print_str("DOLLARS ON BET");
        bc_print_num_ln(C);
        D = D - B[C];
        P_val = P_val + B[C];
        goto line_2810;

line_2780: /* Win 35:1 */
        bc_print_str("YOU WIN");
        bc_print_num_semi(B[C] * 35);
        bc_print_str("DOLLARS ON BET");
        bc_print_num_ln(C);
        D = D - B[C] * 35;
        P_val = P_val + B[C] * 35;
        goto line_2810;

line_2810:
        ; /* Continue loop */
    }

    bc_print_ln();
    bc_print_str("TOTALS:");
    bc_print_str("\t");
    bc_print_str("ME");
    bc_print_str("\t");
    bc_print_str_ln("YOU");
    bc_print_str(" ");
    bc_print_str("\t");
    bc_print_num_semi(D);
    bc_print_str("\t");
    bc_print_num_ln(P_val);

    if (P_val > 0) goto line_2880;
    bc_print_str_ln("OOPS! YOU JUST SPENT YOUR LAST DOLLAR!");
    goto line_3190;

line_2880:
    if (D > 0) goto line_2920;
    bc_print_str_ln("YOU BROKE THE HOUSE!");
    P_val = 101000.0;
    goto line_2960;

line_2920:
    bc_print_str("AGAIN");
    strcpy(Y_str, bc_input_str_default());
    if (strlen(Y_str) > 0 && Y_str[0] == 'Y') goto line_1630;

line_2960:
    if (P_val < 1) goto line_3190;
    bc_print_str("TO WHOM SHALL I MAKE THE CHECK");
    strcpy(B_str, bc_input_str_default());
    bc_print_ln();

    /* Print check */
    for (I = 1; I <= 72; I++) bc_print_str("-");
    bc_tab(50);
    bc_print_str("CHECK NO. ");
    bc_print_num_ln(bc_int(bc_rnd() * 100));
    bc_print_ln();

    /* Build date string */
    strcpy(M_str, D_str);
    strcat(M_str, ", ");
    strcat(M_str, E_str);
    bc_tab(40);
    bc_print_str_ln(M_str);
    bc_print_ln();
    bc_print_ln();

    bc_print_str("PAY TO THE ORDER OF-----");
    bc_print_str(B_str);
    bc_print_str("-----$ ");
    bc_print_num_ln(P_val);
    bc_print_ln();
    bc_print_ln();

    bc_tab(10);
    bc_print_str("THE MEMORY BANK OF NEW YORK");
    bc_print_ln();
    bc_print_ln();
    bc_tab(40);
    bc_print_str_ln("THE COMPUTER");
    bc_tab(40);
    bc_print_str_ln("----------X-----");
    bc_print_ln();

    for (I = 1; I <= 62; I++) bc_print_str("-");
    bc_print_str_ln("COME BACK SOON!");
    goto line_3210;

line_3190:
    bc_print_str_ln("THANKS FOR YOUR MONEY.");
    bc_print_str_ln("I'LL USE IT TO BUY A SOLID GOLD ROULETTE WHEEL");

line_3210:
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
