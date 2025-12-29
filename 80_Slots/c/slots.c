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

/* Global variables matching BASIC */
static double p;        /* Player's winnings/standings */
static double m;        /* Current bet */
static int x, y, z;     /* Slot machine wheels (1-6) */
static char a_str[256]; /* Input string for yes/no */

/* Forward declarations for subroutines */
static void sub_1270(void);  /* Beep 10 times */
static void sub_1310(void);  /* Beep 5 times */

/* --rnd-test mode for testing RND sequence */
static void rnd_test_mode(void) {
    basic_compat_init(72);
    for (int i = 0; i < 100; i++) {
        bc_print_num_ln(bc_rnd());
    }
    basic_compat_cleanup();
}

int main(int argc, char *argv[]) {
    /* Check for --rnd-test mode */
    if (argc > 1 && strcmp(argv[1], "--rnd-test") == 0) {
        rnd_test_mode();
        return 0;
    }

    basic_compat_init(72);

    /* Line 10-30: Title */
    bc_tab(30);
    bc_print_str_ln("SLOTS");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 100-150: Introduction */
    bc_print_str_ln("YOU ARE IN THE H&M CASINO,IN FRONT OF ONE OF OUR");
    bc_print_str_ln("ONE-ARM BANDITS. BET FROM $1 TO $100.");
    bc_print_str_ln("TO PULL THE ARM, PUNCH THE RETURN KEY AFTER MAKING YOUR BET.");
    p = 0;

line_160:
    /* Line 160-200: Get bet */
    bc_print_ln();
    bc_print_str("YOUR BET");
    m = bc_input_num_default();
    if (m > 100) goto line_860;
    if (m < 1) goto line_880;
    m = bc_int(m);

    /* Line 210: GOSUB 1270 - beep sounds */
    sub_1270();

    /* Line 220-260: Spin the wheels */
    bc_print_ln();
    x = bc_int(6 * bc_rnd() + 1);
    y = bc_int(6 * bc_rnd() + 1);
    z = bc_int(6 * bc_rnd() + 1);
    bc_print_ln();

    /* Line 270-320: Print first symbol (X) */
    if (x == 1) goto line_910;
    if (x == 2) goto line_930;
    if (x == 3) goto line_950;
    if (x == 4) goto line_970;
    if (x == 5) goto line_990;
    if (x == 6) goto line_1010;

line_330:
    /* Line 330-380: Print second symbol (Y) */
    if (y == 1) goto line_1030;
    if (y == 2) goto line_1050;
    if (y == 3) goto line_1070;
    if (y == 4) goto line_1090;
    if (y == 5) goto line_1110;
    if (y == 6) goto line_1130;

line_390:
    /* Line 390-440: Print third symbol (Z) */
    if (z == 1) goto line_1150;
    if (z == 2) goto line_1170;
    if (z == 3) goto line_1190;
    if (z == 4) goto line_1210;
    if (z == 5) goto line_1230;
    if (z == 6) goto line_1250;

line_450:
    /* Line 450-470: Check for matches */
    if (x == y) goto line_600;
    if (x == z) goto line_630;

line_470:
    if (y == z) goto line_650;

line_480:
    /* Line 480-520: Lost */
    bc_print_ln();
    bc_print_str_ln("YOU LOST.");
    p = p - m;

line_510:
    bc_print_str("YOUR STANDINGS ARE $");
    bc_print_num_ln(p);

line_520:
    bc_print_str("AGAIN");
    strcpy(a_str, bc_input_str_default());
    if (strcmp(a_str, "Y") == 0) goto line_160;

    /* Line 550-590: End game */
    bc_print_ln();
    if (p < 0) goto line_670;
    if (p == 0) goto line_690;
    if (p > 0) goto line_710;
    goto line_1350;

line_600:
    /* Line 600-620: X == Y */
    if (y == z) goto line_730;
    if (y == 1) goto line_820;
    goto line_1341;

line_630:
    /* Line 630-640: X == Z */
    if (z == 1) goto line_820;
    goto line_470;

line_650:
    /* Line 650-660: Y == Z */
    if (z == 1) goto line_820;
    goto line_1341;

line_670:
    /* Line 670-680: Lost money */
    bc_print_str_ln("PAY UP!  PLEASE LEAVE YOUR MONEY ON THE TERMINAL.");
    goto line_1350;

line_690:
    /* Line 690-700: Broke even */
    bc_print_str_ln("HEY, YOU BROKE EVEN.");
    goto line_1350;

line_710:
    /* Line 710-720: Won money */
    bc_print_str_ln("COLLECT YOUR WINNINGS FROM THE H&M CASHIER.");
    goto line_1350;

line_730:
    /* Line 730-770: Three of a kind */
    if (z == 1) goto line_780;
    bc_print_ln();
    bc_print_str_ln("**TOP DOLLAR**");
    bc_print_str_ln("YOU WON!");
    p = (((10 * m) + m) + p);
    goto line_510;

line_780:
    /* Line 780-810: Jackpot (three bars) */
    bc_print_ln();
    bc_print_str_ln("***JACKPOT***");
    bc_print_str_ln("YOU WON!");
    p = (((100 * m) + m) + p);
    goto line_510;

line_820:
    /* Line 820-850: Double bar (two bars) */
    bc_print_ln();
    bc_print_str_ln("*DOUBLE BAR*");
    bc_print_str_ln("YOU WON!");
    p = (((5 * m) + m) + p);
    goto line_510;

line_860:
    /* Line 860-870: Bet too high */
    bc_print_str_ln("HOUSE LIMITS ARE $100");
    goto line_160;

line_880:
    /* Line 880-890: Bet too low */
    bc_print_str_ln("MINIMUM BET IS $1");
    goto line_160;

    /* Line 900: GOTO 220 - unused in normal flow */

line_910:
    /* Line 910-920: X=1 BAR */
    bc_print_str("BAR");
    sub_1310();
    goto line_330;

line_930:
    /* Line 930-940: X=2 BELL */
    bc_print_str("BELL");
    sub_1310();
    goto line_330;

line_950:
    /* Line 950-960: X=3 ORANGE */
    bc_print_str("ORANGE");
    sub_1310();
    goto line_330;

line_970:
    /* Line 970-980: X=4 LEMON */
    bc_print_str("LEMON");
    sub_1310();
    goto line_330;

line_990:
    /* Line 990-1000: X=5 PLUM */
    bc_print_str("PLUM");
    sub_1310();
    goto line_330;

line_1010:
    /* Line 1010-1020: X=6 CHERRY */
    bc_print_str("CHERRY");
    sub_1310();
    goto line_330;

line_1030:
    /* Line 1030-1040: Y=1 BAR */
    bc_print_str(" BAR");
    sub_1310();
    goto line_390;

line_1050:
    /* Line 1050-1060: Y=2 BELL */
    bc_print_str(" BELL");
    sub_1310();
    goto line_390;

line_1070:
    /* Line 1070-1080: Y=3 ORANGE */
    bc_print_str(" ORANGE");
    sub_1310();
    goto line_390;

line_1090:
    /* Line 1090-1100: Y=4 LEMON */
    bc_print_str(" LEMON");
    sub_1310();
    goto line_390;

line_1110:
    /* Line 1110-1120: Y=5 PLUM */
    bc_print_str(" PLUM");
    sub_1310();
    goto line_390;

line_1130:
    /* Line 1130-1140: Y=6 CHERRY */
    bc_print_str(" CHERRY");
    sub_1310();
    goto line_390;

line_1150:
    /* Line 1150-1160: Z=1 BAR */
    bc_print_str_ln(" BAR");
    goto line_450;

line_1170:
    /* Line 1170-1180: Z=2 BELL */
    bc_print_str_ln(" BELL");
    goto line_450;

line_1190:
    /* Line 1190-1200: Z=3 ORANGE */
    bc_print_str_ln(" ORANGE");
    goto line_450;

line_1210:
    /* Line 1210-1220: Z=4 LEMON */
    bc_print_str_ln(" LEMON");
    goto line_450;

line_1230:
    /* Line 1230-1240: Z=5 PLUM */
    bc_print_str_ln(" PLUM");
    goto line_450;

line_1250:
    /* Line 1250-1260: Z=6 CHERRY */
    bc_print_str_ln(" CHERRY");
    goto line_450;

line_1341:
    /* Line 1341-1344: Double (two matching, not bars) */
    bc_print_ln();
    bc_print_str_ln("DOUBLE!!");
    bc_print_str_ln("YOU WON!");
    p = (((2 * m) + m) + p);
    goto line_510;

line_1350:
    /* Line 1350: End */
    basic_compat_cleanup();
    return 0;
}

/*
 * Line 1270-1300: Beep 10 times (slot machine sound effect)
 * CHR$(7) is the bell/beep character
 */
static void sub_1270(void) {
    for (int q4 = 1; q4 <= 10; q4++) {
        bc_print_str(bc_chr(7));
    }
}

/*
 * Line 1310-1340: Beep 5 times (wheel stop sound effect)
 */
static void sub_1310(void) {
    for (int t8 = 1; t8 <= 5; t8++) {
        bc_print_str(bc_chr(7));
    }
}
