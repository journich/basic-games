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
static double a[51];      /* A(50) - cards array */
static double b[16];      /* B(15) - hand ranking helper */
static double o;          /* O - owns watch/tietack flags */
static double c_money;    /* C - computer's money */
static double s;          /* S - player's money */
static double p;          /* P - pot */
static double x;          /* X - card discard pattern */
static int i_var;         /* I - various uses */
static int z;             /* Z - bet multiplier / card counter */
static int n;             /* N - hand start position */
static double u;          /* U - hand rank value */
static double d;          /* D - high card info */
static double m;          /* M - computer's high card info */
static double b_comp;     /* B - computer's hand rank (from compare) */
static int k;             /* K - general purpose */
static int v;             /* V - bet value / hand type */
static double g;          /* G - player's accumulated bet */
static double t;          /* T - player's bet/draw count input */

static char h_str[16];    /* H$ - hand description part 1 */
static char i_str[16];    /* I$ - hand description part 2 */
static char j_str[16];    /* J$ - saved H$ for player */
static char k_str[16];    /* K$ - saved I$ for player */
static char input_buf[256];

/* FNA(X) = INT(10*RND(1)) - random 0-9 */
static int fna(void) {
    return bc_int(10 * bc_rnd());
}

/* FNB(X) = X - 100*INT(X/100) - get card face value (0-12) */
static int fnb(double x_val) {
    return (int)(x_val - 100 * bc_int(x_val / 100));
}

/* Forward declarations */
static void sub_1740(void);
static void sub_2760(void);

/* GOSUB 1730 - Draw replacement card */
static void sub_1730(void) {
    z = z + 1;
    sub_1740();
}

/* GOSUB 1740 - Generate random card */
static void sub_1740(void) {
    int local_k;
line_1740_retry:
    a[z] = 100 * bc_int(4 * bc_rnd()) + bc_int(100 * bc_rnd());

    /* Line 1750-1760: Validate card */
    if (bc_int(a[z] / 100) > 3) goto line_1740_retry;
    if ((int)(a[z] - 100 * bc_int(a[z] / 100)) > 12) goto line_1740_retry;

    /* Line 1765: Skip duplicate check for first card */
    if (z == 1) return;

    /* Line 1770-1790: Check for duplicates */
    for (local_k = 1; local_k <= z - 1; local_k++) {
        if (a[z] == a[local_k]) goto line_1740_retry;
    }

    /* Line 1800-1830: For replacement cards, swap into position */
    if (z <= 10) return;

    int u_int = (int)u;
    double temp = a[u_int];
    a[u_int] = a[z];
    a[z] = temp;
}

/* GOSUB 1950 - Print card face value */
static void sub_1950(void) {
    k = fnb(a[z]);
    if (k == 9) bc_print_str("JACK");
    if (k == 10) bc_print_str("QUEEN");
    if (k == 11) bc_print_str("KING");
    if (k == 12) bc_print_str("ACE");
    if (k < 9) bc_print_num_semi(k + 2);
}

/* GOSUB 2070 - Print card suit */
static void sub_2070(void) {
    k = bc_int(a[z] / 100);
    if (k == 0) bc_print_str(" CLUBS");
    if (k == 1) bc_print_str(" DIAMONDS");
    if (k == 2) bc_print_str(" HEARTS");
    if (k == 3) bc_print_str(" SPADES");
    /* BASIC comma = tab to next zone */
    bc_print_str("\t");
}

/* GOSUB 1850 - Print hand */
static void sub_1850(void) {
    int local_z;
    for (local_z = n; local_z <= n + 4; local_z++) {
        z = local_z;
        bc_print_num(local_z);
        bc_print_str("--  ");
        sub_1950();
        bc_print_str(" OF");
        sub_2070();
        if (local_z % 2 == 0) {
            bc_print_ln();
        }
    }
    bc_print_ln();
}

/* GOSUB 2760 - Update hand rank for pairs/trips/etc */
static void sub_2760(void) {
    if (u >= 11) goto line_2810;
    u = 11;
    strcpy(h_str, "A PAIR");
    strcpy(i_str, " OF ");
    return;

line_2810:
    if (u != 11) goto line_2910;
    if (b[z] != b[z - 1]) goto line_2870;
    /* Three of a kind */
    strcpy(h_str, "THREE");
    strcpy(i_str, " ");
    u = 13;
    return;

line_2870:
    /* Two pair */
    strcpy(h_str, "TWO P");
    strcpy(i_str, "AIR, ");
    u = 12;
    return;

line_2910:
    if (u > 12) goto line_2960;
    /* Full house (pair + trips) */
    u = 16;
    strcpy(h_str, "FULL H");
    strcpy(i_str, "OUSE, ");
    return;

line_2960:
    if (b[z] != b[z - 1]) goto line_3010;
    /* Four of a kind */
    u = 17;
    strcpy(h_str, "FOUR");
    strcpy(i_str, " ");
    return;

line_3010:
    u = 16;
    strcpy(h_str, "FULL H");
    strcpy(i_str, "OUSE, ");
}

/* GOSUB 2170 - Analyze hand */
static void sub_2170(void) {
    int local_z;
    u = 0;

    /* Check for flush */
    for (local_z = n; local_z <= n + 4; local_z++) {
        z = local_z;
        b[local_z] = fnb(a[local_z]);
        if (local_z == n + 4) continue;
        if (bc_int(a[local_z] / 100) != bc_int(a[local_z + 1] / 100)) continue;
        u = u + 1;
    }

    /* Line 2240-2300: Is it a flush? */
    if (u != 4) goto line_2310;
    x = 11111;
    d = a[n];
    strcpy(h_str, "A FLUS");
    strcpy(i_str, "H IN");
    u = 15;
    return;

line_2310:
    /* Sort hand by face value (bubble sort) */
    for (local_z = n; local_z <= n + 3; local_z++) {
        z = local_z;
        int local_k;
        for (local_k = local_z + 1; local_k <= n + 4; local_k++) {
            if (b[local_z] <= b[local_k]) continue;
            double temp_x = a[local_z];
            a[local_z] = a[local_k];
            b[local_z] = b[local_k];
            a[local_k] = temp_x;
            b[local_k] = (int)(a[local_k] - 100 * bc_int(a[local_k] / 100));
        }
    }

    /* Line 2410-2470: Look for pairs, trips, etc. */
    x = 0;
    for (local_z = n; local_z <= n + 3; local_z++) {
        z = local_z;
        if (b[local_z] != b[local_z + 1]) continue;
        double power = 1;
        for (int pw = 0; pw < local_z - n; pw++) power *= 10;
        x = x + 11 * power;
        d = a[local_z];
        sub_2760();
    }

    /* Line 2480-2610: Check for straight or schmaltz */
    if (x != 0) goto line_2620;

    /* Check for 4-card straight */
    if (b[n] + 3 != b[n + 3]) goto line_2520;
    x = 1111;
    u = 10;

line_2520:
    if (b[n + 1] + 3 != b[n + 4]) goto line_2620;
    if (u != 10) goto line_2600;
    /* Full straight */
    u = 14;
    strcpy(h_str, "STRAIG");
    strcpy(i_str, "HT");
    x = 11111;
    d = a[n + 4];
    return;

line_2600:
    u = 10;
    x = 11110;

line_2620:
    if (u >= 10) goto line_2690;
    /* Schmaltz (high card only) */
    d = a[n + 4];
    strcpy(h_str, "SCHMAL");
    strcpy(i_str, "TZ, ");
    u = 9;
    x = 11000;
    goto line_2740;

line_2690:
    if (u != 10) goto line_2720;
    if (i_var == 1) goto line_2740;
    goto line_2750;

line_2720:
    if (u > 12) goto line_2750;
    if (fnb(d) > 6) goto line_2750;

line_2740:
    i_var = 6;  /* Bad hand */

line_2750:
    return;
}

/* GOSUB 3690 - Print hand description */
static void sub_3690(void) {
    bc_print_str(h_str);
    bc_print_str(i_str);

    if (strcmp(h_str, "A FLUS") != 0) goto line_3750;

    /* Flush - print suit */
    k = bc_int(k / 100);
    /* Call suit printing for flush */
    if (k == 0) bc_print_str(" CLUBS");
    if (k == 1) bc_print_str(" DIAMONDS");
    if (k == 2) bc_print_str(" HEARTS");
    if (k == 3) bc_print_str(" SPADES");
    bc_print_ln();
    return;

line_3750:
    k = fnb(k);
    /* Print face value */
    if (k == 9) bc_print_str("JACK");
    if (k == 10) bc_print_str("QUEEN");
    if (k == 11) bc_print_str("KING");
    if (k == 12) bc_print_str("ACE");
    if (k < 9) bc_print_num_semi(k + 2);

    if (strcmp(h_str, "SCHMAL") == 0) goto line_3790;
    if (strcmp(h_str, "STRAIG") != 0) goto line_3810;

line_3790:
    bc_print_str_ln(" HIGH");
    return;

line_3810:
    bc_print_str_ln("'S");
}

/* GOSUB 3830 - Player can't afford bet */
static void sub_3830(void) {
    bc_print_ln();
    bc_print_str_ln("YOU CAN'T BET WITH WHAT YOU HAVEN'T GOT.");

    /* Line 3850-3960: Try to sell watch */
    if ((int)(o / 2) * 2 == (int)o) goto line_3970;
    bc_print_str("WOULD YOU LIKE TO SELL YOUR WATCH");
    strcpy(input_buf, bc_input_str_default());
    if (input_buf[0] == 'N') goto line_3970;

    if (fna() >= 7) goto line_3930;
    bc_print_str_ln("I'LL GIVE YOU $75 FOR IT.");
    s = s + 75;
    goto line_3950;

line_3930:
    bc_print_str_ln("THAT'S A PRETTY CRUMMY WATCH - I'LL GIVE YOU $25.");
    s = s + 25;

line_3950:
    o = o * 2;
    return;

line_3970:
    /* Line 3970-4080: Try to sell tie tack */
    if ((int)(o / 3) * 3 != (int)o) goto line_4090;
    bc_print_str("WILL YOU PART WITH THAT DIAMOND TIE TACK");
    strcpy(input_buf, bc_input_str_default());
    if (input_buf[0] == 'N') goto line_4080;

    if (fna() >= 6) goto line_4050;
    bc_print_str_ln("YOU ARE NOW $100 RICHER.");
    s = s + 100;
    goto line_4070;

line_4050:
    bc_print_str_ln("IT'S PASTE.  $25.");
    s = s + 25;

line_4070:
    o = o * 3;

line_4080:
    return;

line_4090:
    bc_print_str_ln("YOUR WAD IS SHOT.  SO LONG, SUCKER!");
    basic_compat_cleanup();
    exit(0);
}

/* Forward declare for mutual recursion */
static void sub_3060(void);

/* GOSUB 3480 - Check if computer can afford bet */
static void sub_3480(void) {
    if (c_money - g - v >= 0) goto line_3660;
    if (g != 0) goto line_3520;
    v = (int)c_money;
    return;

line_3520:
    if (c_money - g >= 0) goto line_3360;

    /* Line 3530-3590: Try to buy back watch */
    if ((int)(o / 2) * 2 != (int)o) goto line_3600;
    bc_print_str("WOULD YOU LIKE TO BUY BACK YOUR WATCH FOR $50");
    strcpy(input_buf, bc_input_str_default());
    if (input_buf[0] == 'N') goto line_3600;
    c_money = c_money + 50;
    o = o / 2;
    return;

line_3600:
    /* Line 3600-3660: Try to buy back tie tack */
    if ((int)(o / 3) * 3 != (int)o) goto line_3670_bust;
    bc_print_str("WOULD YOU LIKE TO BUY BACK YOUR TIE TACK FOR $50");
    strcpy(input_buf, bc_input_str_default());
    if (input_buf[0] == 'N') goto line_3670_bust;
    c_money = c_money + 50;
    o = o / 3;

line_3660:
    return;

line_3360:
    bc_print_str_ln("I'LL SEE YOU.");
    k = (int)g;
    return;

line_3670_bust:
    bc_print_str_ln("I'M BUSTED.  CONGRATULATIONS!");
    basic_compat_cleanup();
    exit(0);
}

/* GOSUB 3060 - Get player bet */
static void sub_3060(void) {
line_3060:
    bc_print_ln();
    bc_print_str("WHAT IS YOUR BET");
    t = bc_input_num_default();

    /* Line 3080-3130: Validate bet */
    if (t - bc_int(t) == 0) goto line_3140;
    if (k != 0) goto line_3120;
    if (g != 0) goto line_3120;
    if (t == 0.5) goto line_3410;

line_3120:
    bc_print_str_ln("NO SMALL CHANGE, PLEASE.");
    goto line_3060;

line_3140:
    if (s - g - t >= 0) goto line_3170;
    sub_3830();
    goto line_3060;

line_3170:
    if (t != 0) goto line_3200;
    i_var = 3;  /* Player folds */
    goto line_3380;

line_3200:
    if (g + t >= k) goto line_3230;
    bc_print_str_ln("IF YOU CAN'T SEE MY BET, THEN FOLD.");
    goto line_3060;

line_3230:
    g = g + t;
    if (g == k) goto line_3380;
    if (z != 1) goto line_3420;
    if (g > 5) goto line_3300;
    if (z >= 2) goto line_3350;
    v = 5;
    goto line_3420;

line_3300:
    if (z == 1) goto line_3320;
    if (t <= 25) goto line_3350;

line_3320:
    i_var = 4;  /* Computer folds */
    bc_print_str_ln("I FOLD.");
    return;

line_3350:
    if (z == 2) goto line_3430;
    bc_print_str_ln("I'LL SEE YOU.");
    k = (int)g;

line_3380:
    s = s - g;
    c_money = c_money - k;
    p = p + g + k;

line_3410:
    return;

line_3420:
    if (g > 3 * z) goto line_3350;

line_3430:
    v = (int)(g - k + fna());
    sub_3480();
    bc_print_str("I'LL SEE YOU, AND RAISE YOU");
    bc_print_num_ln(v);
    k = (int)(g + v);
    goto line_3060;
}

/* GOSUB 3050 - Get player bet (resets G) */
static void sub_3050(void) {
    g = 0;
    sub_3060();
}

/* Main function */
int main(int argc, char *argv[]) {
    int q;

    /* Check for --rnd-test mode */
    if (argc > 1 && strcmp(argv[1], "--rnd-test") == 0) {
        int count = 10;
        if (argc > 2) {
            count = atoi(argv[2]);
        }
        basic_compat_init(72);
        for (int r = 0; r < count; r++) {
            bc_print_num_ln(bc_rnd());
        }
        basic_compat_cleanup();
        return 0;
    }

    basic_compat_init(72);

    /* Line 2-6: Header */
    bc_tab(33);
    bc_print_str_ln("POKER");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 40-80: Introduction */
    bc_print_str_ln("WELCOME TO THE CASINO.  WE EACH HAVE $200.");
    bc_print_str_ln("I WILL OPEN THE BETTING BEFORE THE DRAW; YOU OPEN AFTER.");
    bc_print_str_ln("TO FOLD BET 0; TO CHECK BET .5.");
    bc_print_str_ln("ENOUGH TALK -- LET'S GET DOWN TO BUSINESS.");
    bc_print_ln();

    /* Line 90-110: Initialize game state */
    o = 1;
    c_money = 200;
    s = 200;

line_120:
    p = 0;

line_140:
    bc_print_ln();

    /* Line 150: Check if computer is broke */
    if (c_money <= 5) goto line_3670;

    /* Line 160-170: Ante */
    bc_print_str_ln("THE ANTE IS $5.  I WILL DEAL:");
    bc_print_ln();

    /* Line 180-190: Check if player can afford ante */
    if (s > 5) goto line_200;
    sub_3830();

line_200:
    p = p + 10;
    s = s - 5;
    c_money = c_money - 5;

    /* Line 230-250: Deal 10 cards */
    for (z = 1; z <= 10; z++) {
        sub_1740();
    }

    /* Line 260-280: Show player's hand */
    bc_print_str_ln("YOUR HAND:");
    n = 1;
    sub_1850();

    /* Line 290-310: Analyze computer's hand */
    n = 6;
    i_var = 2;
    sub_2170();

    /* Line 320 */
    bc_print_ln();

    /* Line 330-460: Computer decides opening bet */
    if (i_var != 6) goto line_470;

    /* Computer has bad hand - bluff sometimes */
    if (fna() <= 7) goto line_370;
    x = 11100;
    goto line_420;

line_370:
    if (fna() <= 7) goto line_400;
    x = 11110;
    goto line_420;

line_400:
    if (fna() >= 1) goto line_450;
    x = 11111;

line_420:
    i_var = 7;
    z = 23;
    goto line_580;

line_450:
    z = 1;
    goto line_510;

line_470:
    if (u >= 13) goto line_540;

    if (fna() >= 2) goto line_500;
    goto line_420;

line_500:
    z = 0;

line_510:
    k = 0;
    bc_print_str_ln("I CHECK.");
    goto line_620;

line_540:
    if (u <= 16) goto line_570;
    z = 2;
    if (fna() >= 1) goto line_580;

line_570:
    z = 35;

line_580:
    v = z + fna();
    sub_3480();
    bc_print_str("I'LL OPEN WITH $");
    bc_print_num_ln(v);
    k = v;

line_620:
    sub_3050();

    /* Check win/loss from betting */
    if (i_var == 3) goto line_670_iwin;
    if (i_var == 4) goto line_780_youwin;

    /* Line 820: Draw phase */
    bc_print_ln();
    bc_print_str("NOW WE DRAW -- HOW MANY CARDS DO YOU WANT");
    t = bc_input_num_default();

line_840:
    if (t == 0) goto line_980;
    z = 10;

    if (t < 4) goto line_900;
    bc_print_str_ln("YOU CAN'T DRAW MORE THAN THREE CARDS.");
    t = bc_input_num_default();
    goto line_840;

line_900:
    bc_print_str_ln("WHAT ARE THEIR NUMBERS:");
    for (q = 1; q <= (int)t; q++) {
        u = bc_input_num_default();
        sub_1730();
    }
    bc_print_str_ln("YOUR NEW HAND:");
    n = 1;
    sub_1850();

line_980:
    z = 10 + (int)t;

    /* Line 990-1020: Computer draws cards */
    for (u = 6; u <= 10; u++) {
        int u_int = (int)u;
        double power = 1;
        for (int pw = 0; pw < u_int - 6; pw++) power *= 10;
        double power2 = power * 10;
        if (bc_int(x / power) != 10 * bc_int(x / power2)) goto line_1020;
        sub_1730();
    line_1020:;
    }

    /* Line 1030-1090: Print how many cards computer takes */
    bc_print_ln();
    bc_print_str("I AM TAKING");
    bc_print_num(z - 10 - t);
    bc_print_str("CARD");
    if (z == 11 + t) goto line_1090;
    bc_print_str_ln("S");
    bc_print_ln();
    goto line_1100;

line_1090:
    bc_print_ln();

line_1100:
    n = 6;
    v = i_var;
    i_var = 1;
    sub_2170();
    b_comp = u;
    m = d;

    /* Line 1160-1330: Computer decides second bet */
    if (v != 7) goto line_1190;
    z = 28;
    goto line_1330;

line_1190:
    if (i_var != 6) goto line_1220;
    z = 1;
    goto line_1330;

line_1220:
    if (u >= 13) goto line_1270;
    z = 2;
    if (fna() != 6) goto line_1260;
    z = 19;

line_1260:
    goto line_1330;

line_1270:
    if (u >= 16) goto line_1320;
    z = 19;
    if (fna() != 8) goto line_1310;
    z = 11;

line_1310:
    goto line_1330;

line_1320:
    z = 2;

line_1330:
    k = 0;
    sub_3050();

    /* Check win/loss from betting */
    if (i_var == 3) goto line_670_iwin;
    if (i_var == 4) goto line_780_youwin;

    /* Line 1350-1440: Computer response to check */
    if (t != 0.5) goto line_1450;
    if (v == 7) goto line_1400;
    if (i_var != 6) goto line_1400;
    bc_print_str_ln("I'LL CHECK");
    goto line_1460;

line_1400:
    v = z + fna();
    sub_3480();
    bc_print_str("I'LL BET $");
    bc_print_num_ln(v);
    k = v;
    sub_3060();

    /* Check win/loss from betting */
    if (i_var == 3) goto line_670_iwin;
    if (i_var == 4) goto line_780_youwin;

line_1450:
    /* No action needed, fall through */

line_1460:
    bc_print_ln();
    bc_print_str_ln("NOW WE COMPARE HANDS:");

    /* Save player's hand description */
    strcpy(j_str, h_str);
    strcpy(k_str, i_str);

    bc_print_str_ln("MY HAND:");
    n = 6;
    sub_1850();

    n = 1;
    sub_2170();

    bc_print_ln();
    bc_print_str("YOU HAVE ");
    k = (int)d;
    sub_3690();

    /* Restore player's hand description */
    strcpy(h_str, j_str);
    strcpy(i_str, k_str);

    k = (int)m;
    bc_print_str("AND I HAVE ");
    sub_3690();

    /* Line 1640-1720: Determine winner */
    if (b_comp > u) goto line_670_iwin;
    if (u > b_comp) goto line_780_youwin;

    /* Tie on hand rank - check high cards */
    if (strcmp(h_str, "A FLUS") == 0) goto line_1700;

    /* Line 1662-1664 */
    if (fnb(m) < fnb(d)) goto line_780_youwin;
    if (fnb(m) > fnb(d)) goto line_670_iwin;

    /* Line 1670-1690: Drawn hand */
line_1670_drawn:
    bc_print_str_ln("THE HAND IS DRAWN.");
    bc_print_str("ALL $");
    bc_print_num(p);
    bc_print_str_ln("REMAINS IN THE POT.");
    goto line_140;

line_1700:
    if (fnb(m) > fnb(d)) goto line_670_iwin;
    if (fnb(d) > fnb(m)) goto line_780_youwin;
    goto line_1670_drawn;

line_670_iwin:
    bc_print_ln();
    bc_print_str_ln("I WIN.");
    c_money = c_money + p;
    goto line_690_cont;

line_780_youwin:
    bc_print_ln();
    bc_print_str_ln("YOU WIN.");
    s = s + p;

line_690_cont:
    bc_print_str("NOW I HAVE $");
    bc_print_num(c_money);
    bc_print_str("AND YOU HAVE $");
    bc_print_num_ln(s);

line_700_cont:
    bc_print_str("DO YOU WISH TO CONTINUE");
    strcpy(input_buf, bc_input_str_default());
    if (strcmp(input_buf, "YES") == 0) goto line_120;
    if (strcmp(input_buf, "NO") == 0) goto line_4100_end;
    bc_print_str_ln("ANSWER YES OR NO, PLEASE.");
    goto line_700_cont;

line_3670:
    bc_print_str_ln("I'M BUSTED.  CONGRATULATIONS!");
    basic_compat_cleanup();
    return 0;

line_4100_end:
    basic_compat_cleanup();
    return 0;
}
