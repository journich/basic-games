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

/* Array to store successful jump altitudes */
static double A[43];

/* Helper function for comma print with string */
static void bc_print_str_comma(const char *str) {
    bc_print_str(str);
    /* Advance to next print zone (14 characters) */
    int col = bc_pos();
    int next_zone = ((col / 14) + 1) * 14;
    while (bc_pos() < next_zone) {
        bc_print_str(" ");
    }
}

static void run_game(void) {
    double D1, V, V1, A_accel, A2, D, T, I;
    int N, M, J, K, K1;
    char A1_str[256], B1_str[256], Z_str[256];
    int planet;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-40: Title */
    bc_tab(33); bc_print_str_ln("SPLAT");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 50: DIM A(42) - already done statically */

    /* Lines 95-97: Introduction */
    bc_print_str_ln("WELCOME TO 'SPLAT' -- THE GAME THAT SIMULATES A PARACHUTE");
    bc_print_str_ln("JUMP.  TRY TO OPEN YOUR CHUTE AT THE LAST POSSIBLE");
    bc_print_str_ln("MOMENT WITHOUT GOING SPLAT.");

line_118:
    /* Line 118: Initialize variables */
    bc_print_ln();
    bc_print_ln();
    D1 = 0; V = 0; A_accel = 0; N = 0; M = 0;
    D1 = bc_int(9001 * bc_rnd() + 1000);

    /* Line 119: Ask about terminal velocity */
    bc_print_str("SELECT YOUR OWN TERMINAL VELOCITY (YES OR NO)");
    strcpy(A1_str, bc_input_str_default());

line_120:
    /* Lines 120-131: Process terminal velocity */
    if (strcmp(A1_str, "NO") == 0) goto line_128;

line_121:
    if (strcmp(A1_str, "YES") != 0) {
        bc_print_str("YES OR NO");
        strcpy(A1_str, bc_input_str_default());
        goto line_120;
    }

    /* Line 123: Get user-specified terminal velocity */
    bc_print_str("WHAT TERMINAL VELOCITY (MI/HR)");
    V1 = bc_input_num_default();

    /* Line 125: Convert to ft/sec and add variance */
    V1 = V1 * (5280.0 / 3600.0);
    V = V1 + ((V1 * bc_rnd()) / 20) - ((V1 * bc_rnd()) / 20);
    goto line_135;

line_128:
    /* Line 128: Random terminal velocity */
    V1 = bc_int(1000 * bc_rnd());

    /* Line 130: Display and convert */
    bc_print_str("OK.  TERMINAL VELOCITY =");
    bc_print_num_semi(V1);
    bc_print_str_ln("MI/HR");
    V1 = V1 * (5280.0 / 3600.0);
    V = V1 + ((V1 * bc_rnd()) / 20) - ((V1 * bc_rnd()) / 20);

line_135:
    /* Lines 135-136: Ask about acceleration */
    bc_print_str("WANT TO SELECT ACCELERATION DUE TO GRAVITY (YES OR NO)");
    strcpy(B1_str, bc_input_str_default());

line_140:
    /* Lines 140-170: Process acceleration */
    if (strcmp(B1_str, "NO") == 0) goto line_150;

line_141:
    if (strcmp(B1_str, "YES") != 0) {
        bc_print_str("YES OR NO");
        strcpy(B1_str, bc_input_str_default());
        goto line_140;
    }

    /* Line 143: Get user-specified acceleration */
    bc_print_str("WHAT ACCELERATION (FT/SEC/SEC)");
    A2 = bc_input_num_default();

line_145:
    /* Line 145: Add variance to acceleration */
    A_accel = A2 + ((A2 * bc_rnd()) / 20) - ((A2 * bc_rnd()) / 20);
    goto line_205;

line_150:
    /* Lines 150-170: Random planet selection */
    planet = bc_int(1 + (10 * bc_rnd()));
    switch (planet) {
        case 1:
            bc_print_str_ln("FINE. YOU'RE ON MERCURY. ACCELERATION=12.2 FT/SEC/SEC.");
            A2 = 12.2;
            break;
        case 2:
            bc_print_str_ln("ALL RIGHT. YOU'RE ON VENUS. ACCELERATION=28.3 FT/SEC/SEC.");
            A2 = 28.3;
            break;
        case 3:
            bc_print_str_ln("THEN YOU'RE ON EARTH. ACCELERATION=32.16 FT/SEC/SEC.");
            A2 = 32.16;
            break;
        case 4:
            bc_print_str_ln("FINE. YOU'RE ON THE MOON. ACCELERATION=5.15 FT/SEC/SEC.");
            A2 = 5.15;
            break;
        case 5:
            bc_print_str_ln("ALL RIGHT. YOU'RE ON MARS. ACCELERATION=12.5 FT/SEC/SEC.");
            A2 = 12.5;
            break;
        case 6:
            bc_print_str_ln("THEN YOU'RE ON JUPITER. ACCELERATION=85.2 FT/SEC/SEC.");
            A2 = 85.2;
            break;
        case 7:
            bc_print_str_ln("FINE. YOU'RE ON SATURN. ACCELERATION=37.6 FT/SEC/SEC.");
            A2 = 37.6;
            break;
        case 8:
            bc_print_str_ln("ALL RIGHT. YOU'RE ON URANUS. ACCELERATION=33.8 FT/SEC/SEC.");
            A2 = 33.8;
            break;
        case 9:
            bc_print_str_ln("THEN YOU'RE ON NEPTUNE. ACCELERATION=39.6 FT/SEC/SEC.");
            A2 = 39.6;
            break;
        case 10:
            bc_print_str_ln("FINE. YOU'RE ON THE SUN. ACCELERATION=896 FT/SEC/SEC.");
            A2 = 896;
            break;
    }
    goto line_145;

line_205:
    /* Lines 205-219: Display status and get timer */
    bc_print_ln();
    bc_print_str("    ALTITUDE         =");
    bc_print_num_semi(D1);
    bc_print_str_ln("FT");
    bc_print_str("    TERM. VELOCITY   =");
    bc_print_num_semi(V1);
    bc_print_str_ln("FT/SEC +/-5%");
    bc_print_str("    ACCELERATION     =");
    bc_print_num_semi(A2);
    bc_print_str_ln("FT/SEC/SEC +/-5%");
    bc_print_str_ln("SET THE TIMER FOR YOUR FREEFALL.");
    bc_print_str("HOW MANY SECONDS");
    T = bc_input_num_default();
    bc_print_str_ln("HERE WE GO.");
    bc_print_ln();
    bc_print_str("TIME (SEC)");
    bc_print_str_comma("");
    bc_print_str_ln("DIST TO FALL (FT)");
    bc_print_str("==========");
    bc_print_str_comma("");
    bc_print_str_ln("=================");

    /* Lines 300-360: Freefall loop (before terminal velocity) */
    for (I = 0; I <= T; I += (T / 8.0)) {
        if (I > V / A_accel) goto line_400;
        D = D1 - ((A_accel / 2) * I * I);
        if (D <= 0) goto line_1000;
        bc_print_num_comma(I);
        bc_print_num_ln(D);
    }
    goto line_500;

line_400:
    /* Lines 400-440: Terminal velocity reached */
    bc_print_str("TERMINAL VELOCITY REACHED AT T PLUS");
    bc_print_num_semi(V / A_accel);
    bc_print_str_ln("SECONDS.");
    for (; I <= T; I += (T / 8.0)) {
        D = D1 - ((V * V / (2 * A_accel)) + (V * (I - (V / A_accel))));
        if (D <= 0) goto line_1010;
        bc_print_num_comma(I);
        bc_print_num_ln(D);
    }

line_500:
    /* Lines 500-752: Chute open - evaluate performance */
    bc_print_str_ln("CHUTE OPEN");
    K = 0;
    K1 = 0;
    for (J = 0; J <= 42; J++) {
        if (A[J] == 0) goto line_620;
        K = K + 1;
        if (D >= A[J]) continue;
        K1 = K1 + 1;
    }
    goto line_620;

line_620:
    /* Line 620: Record this jump */
    A[J] = D;
    if (J > 2) goto line_650;

    /* Lines 635-639: First 3 jumps message */
    bc_print_str("AMAZING!!! NOT BAD FOR YOUR ");
    if (J == 0) bc_print_str("1ST ");
    if (J == 1) bc_print_str("2ND ");
    if (J == 2) bc_print_str("3RD ");
    bc_print_str_ln("SUCCESSFUL JUMP!!!");
    goto line_2000;

line_650:
    /* Lines 650-752: Performance evaluation */
    if (K - K1 <= 0.1 * K) goto line_700;
    if (K - K1 <= 0.25 * K) goto line_710;
    if (K - K1 <= 0.5 * K) goto line_720;
    if (K - K1 <= 0.75 * K) goto line_730;
    if (K - K1 <= 0.9 * K) goto line_740;
    goto line_750;

line_700:
    bc_print_str("WOW!  THAT'S SOME JUMPING.  OF THE");
    bc_print_num_semi(K);
    bc_print_str_ln("SUCCESSFUL JUMPS");
    bc_print_str("BEFORE YOURS, ONLY");
    bc_print_num_semi(K - K1);
    bc_print_str_ln("OPENED THEIR CHUTES LOWER THAN");
    bc_print_str_ln("YOU DID.");
    goto line_2000;

line_710:
    bc_print_str("PRETTY GOOD! ");
    bc_print_num_semi(K);
    bc_print_str_ln("SUCCESSFUL JUMPS PRECEDED YOURS AND ONLY");
    bc_print_num_semi(K - K1);
    bc_print_str_ln(" OF THEM GOT LOWER THAN YOU DID BEFORE THEIR CHUTES");
    bc_print_str_ln("OPENED.");
    goto line_2000;

line_720:
    bc_print_str("NOT BAD.  THERE HAVE BEEN");
    bc_print_num_semi(K);
    bc_print_str_ln("SUCCESSFUL JUMPS BEFORE YOURS.");
    bc_print_str("YOU WERE BEATEN OUT BY");
    bc_print_num_semi(K - K1);
    bc_print_str_ln("OF THEM.");
    goto line_2000;

line_730:
    bc_print_str("CONSERVATIVE, AREN'T YOU?  YOU RANKED ONLY");
    bc_print_num_semi(K - K1);
    bc_print_str_ln("IN THE");
    bc_print_num_semi(K);
    bc_print_str_ln("SUCCESSFUL JUMPS BEFORE YOURS.");
    goto line_2000;

line_740:
    bc_print_str_ln("HUMPH!  DON'T YOU HAVE ANY SPORTING BLOOD?  THERE WERE");
    bc_print_num_semi(K);
    bc_print_str_ln("SUCCESSFUL JUMPS BEFORE YOURS AND YOU CAME IN");
    bc_print_num_semi(K1);
    bc_print_str_ln("JUMPS");
    bc_print_str_ln("BETTER THAN THE WORST.  SHAPE UP!!!");
    goto line_2000;

line_750:
    bc_print_str("HEY!  YOU PULLED THE RIP CORD MUCH TOO SOON.  ");
    bc_print_num_semi(K);
    bc_print_str_ln("SUCCESSFUL");
    bc_print_str("JUMPS BEFORE YOURS AND YOU CAME IN NUMBER");
    bc_print_num_semi(K - K1);
    bc_print_str_ln("!  GET WITH IT!");
    goto line_2000;

line_1000:
    /* Line 1000: SPLAT before terminal velocity */
    bc_print_num_comma(bc_sqr(2 * D1 / A_accel));
    bc_print_str_ln("SPLAT");
    goto line_1005;

line_1010:
    /* Line 1010: SPLAT after terminal velocity */
    bc_print_num_comma((V / A_accel) + ((D1 - (V * V / (2 * A_accel))) / V));
    bc_print_str_ln("SPLAT");

line_1005:
    /* Lines 800-809, 1005: Death messages */
    {
        int msg = bc_int(1 + (10 * bc_rnd()));
        switch (msg) {
            case 1:
                bc_print_str_ln("REQUIESCAT IN PACE.");
                break;
            case 2:
                bc_print_str_ln("MAY THE ANGEL OF HEAVEN LEAD YOU INTO PARADISE.");
                break;
            case 3:
                bc_print_str_ln("REST IN PEACE.");
                break;
            case 4:
                bc_print_str_ln("SON-OF-A-GUN.");
                break;
            case 5:
                bc_print_str_ln("#$%&&%!$");
                break;
            case 6:
                bc_print_str_ln("A KICK IN THE PANTS IS A BOOST IF YOU'RE HEADED RIGHT.");
                break;
            case 7:
                bc_print_str_ln("HMMM. SHOULD HAVE PICKED A SHORTER TIME.");
                break;
            case 8:
                bc_print_str_ln("MUTTER. MUTTER. MUTTER.");
                break;
            case 9:
                bc_print_str_ln("PUSHING UP DAISIES.");
                break;
            case 10:
                bc_print_str_ln("EASY COME, EASY GO.");
                break;
        }
    }
    bc_print_str_ln("I'LL GIVE YOU ANOTHER CHANCE.");

line_2000:
    /* Lines 2000-2007: Play again? */
    bc_print_str("DO YOU WANT TO PLAY AGAIN");
    strcpy(Z_str, bc_input_str_default());

line_2001:
    if (strcmp(Z_str, "YES") == 0) goto line_118;
    if (strcmp(Z_str, "NO") == 0) goto line_2005;
    bc_print_str_ln("YES OR NO");
    goto line_2000;

line_2005:
    bc_print_str("PLEASE");
    strcpy(Z_str, bc_input_str_default());
    if (strcmp(Z_str, "YES") == 0) goto line_118;

line_2006:
    if (strcmp(Z_str, "NO") != 0) {
        bc_print_str("YES OR NO ");
        strcpy(Z_str, bc_input_str_default());
        if (strcmp(Z_str, "YES") == 0) goto line_118;
        goto line_2006;
    }

    /* Line 2007: Final exit */
    bc_print_str_ln("SSSSSSSSSS.");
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
