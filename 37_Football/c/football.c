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
#include <math.h>
#include "basic_compat.h"

/* Arrays (1-indexed) */
static int a[21];       /* Team 1 play mapping */
static int b[21];       /* Team 2 play mapping */
static int c[41];       /* Combined play numbers */
static int h[3];        /* Scores: h[1]=team1, h[2]=team2 */
static int t_arr[3];    /* Opponent: t_arr[1]=2, t_arr[2]=1 */
static int w[3];        /* Direction multiplier */
static int x_arr[3];    /* Goal line position */
static int y_arr[3];    /* Direction */
static int z_arr[3];    /* End zone position */
static int d_arr[3];    /* Display offset */
static const char *m_str[3];  /* Direction arrows */

/* Play names */
static const char *plays[21] = {
    "",  /* 0 unused */
    "PITCHOUT", "TRIPLE REVERSE", "DRAW", "QB SNEAK", "END AROUND",
    "DOUBLE REVERSE", "LEFT SWEEP", "RIGHT SWEEP", "OFF TACKLE",
    "WISHBONE OPTION", "FLARE PASS", "SCREEN PASS",
    "ROLL OUT OPTION", "RIGHT CURL", "LEFT CURL", "WISHBONE OPTION",
    "SIDELINE PASS", "HALF-BACK OPTION", "RAZZLE-DAZZLE", "BOMB!!!!"
};

/* DATA for play number scrambling */
static const int team1_data[20] = {17,8,4,14,19,3,10,1,7,11,15,9,5,20,13,18,16,2,12,6};
static const int team2_data[20] = {20,2,17,5,8,18,12,11,1,4,19,14,10,7,9,15,6,13,16,3};

static int e;           /* Score limit */
static int t;           /* Current team */
static int p;           /* Ball position */
static int d;           /* Down */
static int s;           /* First down marker */
static int c_flag;      /* Yards to go type (4=first down, 8=goal) */
static int p1, p2;      /* Play numbers */

static void print_separator(void) {
    for (int i = 1; i <= 72; i++) {
        bc_print_str("+");
    }
    bc_print_ln();
}

static void print_equals(void) {
    for (int i = 1; i <= 72; i++) {
        bc_print_str("=");
    }
}

static void print_field(void) {
    bc_print_str("TEAM 1 [0   10   20   30   40   50   60   70   80   90");
    bc_print_str_ln("   100] TEAM 2");
    bc_print_ln();
}

static void print_position(void) {
    bc_tab(d_arr[t] + 5 + p / 2);
    bc_print_str_ln(m_str[t]);
}

static void print_scores(void) {
    bc_print_ln();
    bc_print_str("TEAM 1 SCORE IS");
    bc_print_num_ln(h[1]);
    bc_print_str("TEAM 2 SCORE IS");
    bc_print_num_ln(h[2]);
    bc_print_ln();
}

static void run_game(void) {
    const char *a_str;
    int i, n, k, y, u, q;
    double g, r, f;
    int l;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Title */
    bc_tab(32);
    bc_print_str_ln("FOOTBALL");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    bc_print_str_ln("PRESENTING N.F.U. FOOTBALL (NO FORTRAN USED)");
    bc_print_ln();
    bc_print_ln();

line_150:
    bc_print_str("DO YOU WANT INSTRUCTIONS");
    a_str = bc_input_str_default();
    if (strcmp(a_str, "NO") == 0 || strcmp(a_str, "no") == 0) {
        goto line_290;
    }
    if (strcmp(a_str, "YES") != 0 && strcmp(a_str, "yes") != 0) {
        goto line_150;
    }

    /* Instructions */
    bc_print_str_ln("THIS IS A FOOTBALL GAME FOR TWO TEAMS IN WHICH PLAYERS MUST");
    bc_print_str_ln("PREPARE A TAPE WITH A DATA STATEMENT (1770 FOR TEAM 1,");
    bc_print_str_ln("1780 FOR TEAM 2) IN WHICH EACH TEAM SCRAMBLES NOS. 1-20");
    bc_print_str_ln("THESE NUMBERS ARE THEN ASSIGNED TO TWENTY GIVEN PLAYS.");
    bc_print_str_ln("A LIST OF NOS. AND THEIR PLAYS IS PROVIDED WITH");
    bc_print_str_ln("BOTH TEAMS HAVING THE SAME PLAYS. THE MORE SIMILAR THE");
    bc_print_str_ln("PLAYS THE LESS YARDAGE GAINED.  SCORES ARE GIVEN");
    bc_print_str_ln("WHENEVER SCORES ARE MADE. SCORES MAY ALSO BE OBTAINED");
    bc_print_str_ln("BY INPUTTING 99,99 FOR PLAY NOS. TO PUNT OR ATTEMPT A");
    bc_print_str_ln("FIELD GOAL, INPUT 77,77 FOR PLAY NUMBERS. QUESTIONS WILL BE");
    bc_print_str_ln("ASKED THEN. ON 4TH DOWN, YOU WILL ALSO BE ASKED WHETHER");
    bc_print_str_ln("YOU WANT TO PUNT OR ATTEMPT A FIELD GOAL. IF THE ANSWER TO");
    bc_print_str_ln("BOTH QUESTIONS IS NO IT WILL BE ASSUMED YOU WANT TO");
    bc_print_str_ln("TRY AND GAIN YARDAGE. ANSWER ALL QUESTIONS YES OR NO.");
    bc_print_str_ln("THE GAME IS PLAYED UNTIL PLAYERS TERMINATE (CONTROL-C).");
    bc_print_str_ln("PLEASE PREPARE A TAPE AND RUN.");
    goto line_end;

line_290:
    bc_print_ln();
    bc_print_str("PLEASE INPUT SCORE LIMIT ON GAME");
    e = (int)bc_input_num_default();

    /* Initialize play mappings from DATA */
    for (i = 1; i <= 40; i++) {
        if (i <= 20) {
            n = team1_data[i - 1];
            a[n] = i;
            c[i] = n;
        } else {
            n = team2_data[i - 21];
            b[n] = i - 20;
            c[i] = n;
        }
    }

    /* Print play charts */
    l = 0;
    t = 1;

line_410:
    bc_print_str("TEAM");
    bc_print_num_semi(t);
    bc_print_str_ln("PLAY CHART");
    bc_print_str_ln("NO.      PLAY");
    for (i = 1; i <= 20; i++) {
        bc_print_num_semi(c[i + l]);
        bc_tab(6);
        bc_print_str_ln(plays[i]);
    }

    l = l + 20;
    t = 2;
    bc_print_ln();
    bc_print_str_ln("TEAR OFF HERE----------------------------------------------");
    for (int x = 1; x <= 11; x++) {
        bc_print_ln();
    }
    /* Delay removed for C version */
    if (l == 20) goto line_410;

    /* Initialize game state */
    d_arr[1] = 0;
    d_arr[2] = 3;
    m_str[1] = "--->";
    m_str[2] = "<---";
    h[1] = 0;
    h[2] = 0;
    t_arr[1] = 2;
    t_arr[2] = 1;
    w[1] = -1;
    w[2] = 1;
    x_arr[1] = 100;
    x_arr[2] = 0;
    y_arr[1] = 1;
    y_arr[2] = -1;
    z_arr[1] = 0;
    z_arr[2] = 100;

    print_field();
    bc_print_str_ln("TEAM 1 DEFENDS 0 YD GOAL -- TEAM 2 DEFENDS 100 YD GOAL.");
    t = bc_int(2.0 * bc_rnd() + 1.0);

    bc_print_ln();
    bc_print_str_ln("THE COIN IS FLIPPED");

line_765:
    p = x_arr[t] - y_arr[t] * 40;
    print_separator();
    bc_print_ln();
    bc_print_str("TEAM");
    bc_print_num_semi(t);
    bc_print_str_ln("RECEIVES KICK-OFF");
    k = bc_int(26.0 * bc_rnd() + 40.0);

line_790:
    p = p - y_arr[t] * k;

line_794:
    if (w[t] * p < z_arr[t] + 10) goto line_810;
    bc_print_ln();
    bc_print_str_ln("BALL WENT OUT OF ENDZONE --AUTOMATIC TOUCHBACK--");
    goto line_870;

line_810:
    bc_print_str("BALL WENT");
    bc_print_num_semi(k);
    bc_print_str("YARDS.  NOW ON");
    bc_print_num_ln(p);
    print_position();

line_830:
    bc_print_str("TEAM");
    bc_print_num_semi(t);
    bc_print_str("DO YOU WANT TO RUNBACK");
    a_str = bc_input_str_default();
    if (strcmp(a_str, "YES") == 0 || strcmp(a_str, "yes") == 0) goto line_1430;
    if (strcmp(a_str, "NO") != 0 && strcmp(a_str, "no") != 0) goto line_830;
    if (w[t] * p < z_arr[t]) goto line_880;

line_870:
    p = z_arr[t] - w[t] * 20;

line_880:
    d = 1;
    s = p;

line_885:
    print_equals();
    bc_print_ln();
    bc_print_str("TEAM");
    bc_print_num_semi(t);
    bc_print_str("DOWN");
    bc_print_num_semi(d);
    bc_print_str("ON");
    bc_print_num_ln(p);

    if (d != 1) goto line_900;
    if (y_arr[t] * (p + y_arr[t] * 10) < x_arr[t]) {
        c_flag = 4;
    } else {
        c_flag = 8;
    }

line_900:
    if (c_flag == 8) {
        bc_tab(27);
        bc_print_num_semi(x_arr[t] - y_arr[t] * p);
        bc_print_str_ln("YARDS");
    } else {
        bc_tab(27);
        bc_print_num_semi(10 - (y_arr[t] * p - y_arr[t] * s));
        bc_print_str_ln("YARDS TO 1ST DOWN");
    }

    print_position();
    if (d == 4) goto line_1180;

line_920:
    u = bc_int(3.0 * bc_rnd() - 1.0);

line_940:
    bc_print_str("INPUT OFFENSIVE PLAY, DEFENSIVE PLAY");
    if (t == 2) {
        p2 = (int)bc_input_num_default();
        p1 = (int)bc_input_num_default();
    } else {
        p1 = (int)bc_input_num_default();
        p2 = (int)bc_input_num_default();
    }

    if (p1 == 77) goto line_1180;
    if (p1 == 99) goto line_1800;
    if (p1 > 20 || p1 < 1 || p2 > 20 || p2 < 1) {
        bc_print_str_ln("ILLEGAL PLAY NUMBER, CHECK AND");
        goto line_940;
    }

    /* Calculate yardage */
    y = bc_int(bc_abs(a[p1] - b[p2]) / 19.0 * ((x_arr[t] - y_arr[t] * p + 25) * bc_rnd() - 15));

    bc_print_ln();
    if (t == 1) {
        if (a[p1] >= 11) goto line_1020;
    } else {
        if (b[p2] >= 11) goto line_1020;
    }
    bc_print_str_ln("THE BALL WAS RUN");
    goto line_1050;

line_1020:
    if (u != 0) {
        g = bc_rnd();
        if (g <= 0.025 && y > 2) {
            bc_print_str_ln("PASS COMPLETED");
        } else {
            bc_print_str_ln("QUARTERBACK SCRAMBLED");
        }
    } else {
        bc_print_str("PASS INCOMPLETE TEAM");
        bc_print_num_ln(t);
        y = 0;
    }

line_1050:
    p = p - w[t] * y;
    bc_print_ln();
    bc_print_str("NET YARDS GAINED ON DOWN");
    bc_print_num_semi(d);
    bc_print_str("ARE ");
    bc_print_num_ln(y);

    g = bc_rnd();
    if (g < 0.025) {
        bc_print_ln();
        bc_print_str("** LOSS OF POSSESSION FROM TEAM");
        bc_print_num_semi(t);
        bc_print_str("TO TEAM");
        bc_print_num_ln(t_arr[t]);
        bc_print_ln();
        print_separator();
        bc_print_ln();
        t = t_arr[t];
        goto line_830;
    }

    if (y_arr[t] * p >= x_arr[t]) goto line_1320;
    if (w[t] * p >= z_arr[t]) goto line_1230;
    if (y_arr[t] * p - y_arr[t] * s >= 10) goto line_880;

    d = d + 1;
    if (d != 5) goto line_885;

    bc_print_ln();
    bc_print_str("CONVERSION UNSUCCESSFUL TEAM");
    bc_print_num_ln(t);
    t = t_arr[t];
    print_separator();
    goto line_880;

line_1180:
    bc_print_str("DOES TEAM");
    bc_print_num_semi(t);
    bc_print_str("WANT TO PUNT");
    a_str = bc_input_str_default();
    if (strcmp(a_str, "NO") == 0 || strcmp(a_str, "no") == 0) goto line_1200;
    if (strcmp(a_str, "YES") != 0 && strcmp(a_str, "yes") != 0) goto line_1180;

    bc_print_ln();
    bc_print_str("TEAM");
    bc_print_num_semi(t);
    bc_print_str_ln("WILL PUNT");
    g = bc_rnd();
    if (g < 0.025) {
        bc_print_ln();
        bc_print_str("** LOSS OF POSSESSION FROM TEAM");
        bc_print_num_semi(t);
        bc_print_str("TO TEAM");
        bc_print_num_ln(t_arr[t]);
        bc_print_ln();
        print_separator();
        bc_print_ln();
        t = t_arr[t];
        goto line_830;
    }
    print_separator();
    k = bc_int(25.0 * bc_rnd() + 35.0);
    t = t_arr[t];
    goto line_790;

line_1200:
    bc_print_str("DOES TEAM");
    bc_print_num_semi(t);
    bc_print_str("WANT TO ATTEMPT A FIELD GOAL");
    a_str = bc_input_str_default();
    if (strcmp(a_str, "YES") == 0 || strcmp(a_str, "yes") == 0) goto line_1640;
    if (strcmp(a_str, "NO") != 0 && strcmp(a_str, "no") != 0) goto line_1200;
    goto line_920;

line_1230:
    bc_print_ln();
    bc_print_str_ln("SAFETY AGAINST TEAM");
    bc_print_num_semi(t);
    bc_print_str_ln("**********************OH-OH");
    h[t_arr[t]] = h[t_arr[t]] + 2;
    print_scores();
    if (h[t] >= e) goto line_win;

    bc_print_str("TEAM");
    bc_print_num_semi(t);
    bc_print_str("DO YOU WANT TO PUNT INSTEAD OF A KICKOFF");
    a_str = bc_input_str_default();
    p = z_arr[t] - w[t] * 20;
    if (strcmp(a_str, "YES") == 0 || strcmp(a_str, "yes") == 0) {
        bc_print_ln();
        bc_print_str("TEAM");
        bc_print_num_semi(t);
        bc_print_str_ln("WILL PUNT");
        print_separator();
        k = bc_int(25.0 * bc_rnd() + 35.0);
        t = t_arr[t];
        goto line_790;
    }
    goto line_880;

line_1320:
    bc_print_ln();
    bc_print_str("TOUCHDOWN BY TEAM");
    bc_print_num_semi(t);
    bc_print_str_ln("*********************YEA TEAM");
    q = 7;
    g = bc_rnd();
    if (g > 0.1) {
        bc_print_str_ln("EXTRA POINT GOOD");
    } else {
        q = 6;
        bc_print_str_ln("EXTRA POINT NO GOOD");
    }
    h[t] = h[t] + q;
    print_scores();
    if (h[t] >= e) goto line_win;
    t = t_arr[t];
    goto line_765;

line_1430:
    k = bc_int(9.0 * bc_rnd() + 1.0);
    r = bc_int(((x_arr[t] - y_arr[t] * p + 25) * bc_rnd() - 15) / k);
    p = p - w[t] * (int)r;
    bc_print_ln();
    bc_print_str("RUNBACK TEAM");
    bc_print_num_semi(t);
    bc_print_num_semi((int)r);
    bc_print_str_ln("YARDS");
    g = bc_rnd();
    if (g < 0.025) {
        bc_print_ln();
        bc_print_str("** LOSS OF POSSESSION FROM TEAM");
        bc_print_num_semi(t);
        bc_print_str("TO TEAM");
        bc_print_num_ln(t_arr[t]);
        bc_print_ln();
        print_separator();
        bc_print_ln();
        t = t_arr[t];
        goto line_830;
    }
    if (y_arr[t] * p >= x_arr[t]) goto line_1320;
    if (w[t] * p >= z_arr[t]) goto line_1230;
    goto line_880;

line_1640:
    bc_print_ln();
    bc_print_str("TEAM");
    bc_print_num_semi(t);
    bc_print_str_ln("WILL ATTEMPT A FIELD GOAL");
    g = bc_rnd();
    if (g < 0.025) {
        bc_print_ln();
        bc_print_str("** LOSS OF POSSESSION FROM TEAM");
        bc_print_num_semi(t);
        bc_print_str("TO TEAM");
        bc_print_num_ln(t_arr[t]);
        bc_print_ln();
        print_separator();
        bc_print_ln();
        t = t_arr[t];
        goto line_830;
    }
    f = bc_int(35.0 * bc_rnd() + 20.0);
    bc_print_ln();
    bc_print_str("KICK IS");
    bc_print_num_semi((int)f);
    bc_print_str_ln("YARDS LONG");
    p = p - w[t] * (int)f;
    g = bc_rnd();
    if (g < 0.35) {
        bc_print_str_ln("BALL WENT WIDE");
        goto line_1740;
    }
    if (y_arr[t] * p < x_arr[t]) goto line_1740;
    bc_print_str("FIELD GOAL GOOD FOR TEAM");
    bc_print_num_semi(t);
    bc_print_str_ln("*********************YEA");
    h[t] = h[t] + 3;
    print_scores();
    if (h[t] >= e) goto line_win;
    t = t_arr[t];
    goto line_765;

line_1740:
    bc_print_str("FIELD GOAL UNSUCCESFUL TEAM");
    bc_print_num_semi(t);
    bc_print_str_ln("-----------------TOO BAD");
    print_separator();
    if (y_arr[t] * p >= x_arr[t] + 10) {
        t = t_arr[t];
        goto line_794;
    }
    bc_print_ln();
    bc_print_str("BALL NOW ON");
    bc_print_num_ln(p);
    t = t_arr[t];
    print_position();
    goto line_830;

line_1800:
    if (p1 != 99) {
        bc_print_str_ln("ILLEGAL PLAY NUMBER, CHECK AND");
        goto line_940;
    }
    print_scores();
    if (h[t] >= e) goto line_win;
    goto line_940;

line_win:
    bc_print_str("TEAM");
    bc_print_num_semi(t);
    bc_print_str_ln("WINS*******************");
    goto line_end;

line_end:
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
