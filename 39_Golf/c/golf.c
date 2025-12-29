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

/* Course data: distance, par, right hazard, left hazard */
static int course_dist[19] = {0, 361, 389, 206, 500, 408, 359, 424, 388, 196,
                               400, 560, 132, 357, 294, 475, 375, 180, 550};
static int course_par[19] = {0, 4, 4, 3, 5, 4, 4, 4, 4, 3, 4, 5, 3, 4, 4, 5, 4, 3, 5};
static int course_right[19] = {0, 4, 3, 4, 7, 2, 6, 4, 4, 7, 7, 7, 2, 4, 2, 2, 4, 6, 6};
static int course_left[19] = {0, 2, 3, 2, 2, 4, 4, 2, 4, 2, 2, 2, 2, 4, 4, 3, 2, 2, 6};

static int l[11];       /* Location array */
static int g1 = 18;     /* Total holes */
static int g2 = 0;      /* Total score */
static int g3 = 0;      /* Total par */
static int a_shown = 0; /* Club guide shown */
static double n = 0.8;  /* Trap difficulty */
static int s1 = 0;      /* Score for current hole */
static int s2 = 0;      /* Total strokes */
static int f = 1;       /* Current hole */
static int h;           /* Handicap */
static int t;           /* Worst difficulty type */
static int d, p;        /* Distance to hole, par */
static int d1, d2;      /* Shot distance, distance remaining */
static double o;        /* Off-line distance */
static double w;        /* Swing power */
static int c;           /* Club chosen */
static int b;           /* Previous distance */
static int j = 0;       /* Penalty counter */
static int k = 0;       /* Putt counter */
static int q = 0;       /* Difficulty counter */
static int x;           /* Hazard index */

static void print_hazard(int hazard) {
    switch (hazard) {
        case 1: bc_print_str_ln("FAIRWAY."); break;
        case 2: bc_print_str_ln("ROUGH."); break;
        case 3: bc_print_str_ln("TREES."); break;
        case 4: bc_print_str_ln("ADJACENT FAIRWAY."); break;
        case 5: bc_print_str_ln("TRAP."); break;
        case 6: bc_print_str_ln("WATER."); break;
        default: bc_print_str_ln("OUT OF BOUNDS."); break;
    }
}

static void run_game(void) {
    double s9;
    int i;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Title */
    bc_tab(34);
    bc_print_str_ln("GOLF");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    bc_print_str_ln("WELCOME TO THE CREATIVE COMPUTING COUNTRY CLUB,");
    bc_print_str_ln("AN EIGHTEEN HOLE CHAMPIONSHIP LAYOUT LOCATED A SHORT");
    bc_print_str_ln("DISTANCE FROM SCENIC DOWNTOWN MORRISTOWN.  THE");
    bc_print_str_ln("COMMENTATOR WILL EXPLAIN THE GAME AS YOU PLAY.");
    bc_print_str_ln("ENJOY YOUR GAME; SEE YOU AT THE 19TH HOLE...");
    bc_print_ln();
    bc_print_ln();

line_80:
    bc_print_str("WHAT IS YOUR HANDICAP");
    h = (int)bc_input_num_default();
    bc_print_ln();
    if (h > 30 || h < 0) {
        bc_print_str_ln("PGA HANDICAPS RANGE FROM 0 TO 30.");
        goto line_80;
    }

    bc_print_str_ln("DIFFICULTIES AT GOLF INCLUDE:");
    bc_print_str_ln("0=HOOK, 1=SLICE, 2=POOR DISTANCE, 4=TRAP SHOTS, 5=PUTTING");
line_140:
    bc_print_str("WHICH ONE (ONLY ONE) IS YOUR WORST");
    t = (int)bc_input_num_default();
    bc_print_ln();
    if (t > 5) goto line_140;

    s1 = 0;
    g2 = 0;
    g3 = 0;
    f = 1;

line_230:
    l[0] = 0;
    j = 0;
    q = 0;
    s2 = s2 + 1;
    k = 0;

    if (f == 1) goto line_310;

    bc_print_str("YOUR SCORE ON HOLE");
    bc_print_num_semi(f - 1);
    bc_print_str("WAS");
    bc_print_num_ln(s1);

line_1750:
    g2 = g2 + s1;
    bc_print_str("TOTAL PAR FOR");
    bc_print_num_semi(f - 1);
    bc_print_str("HOLES IS");
    bc_print_num_semi(g3);
    bc_print_str("  YOUR TOTAL IS");
    bc_print_num_ln(g2);

    if (g1 == f - 1) goto line_end;

    /* Score commentary */
    if (s1 > p + 2) {
        bc_print_str_ln("KEEP YOUR HEAD DOWN.");
    } else if (s1 == p) {
        bc_print_str_ln("A PAR.  NICE GOING.");
    } else if (s1 == p - 1) {
        bc_print_str_ln("A BIRDIE.");
    } else if (s1 == p - 2) {
        if (p == 3) {
            bc_print_str_ln("A HOLE IN ONE.");
        } else {
            bc_print_str_ln("A GREAT BIG EAGLE.");
        }
    }

line_310:
    if (f == 19) goto line_end;
    s1 = 0;
    bc_print_ln();

line_320:
    if (s1 == 0) goto line_1590;
    if (l[0] < 1) goto line_1150;
    x = 0;
    if (l[0] > 5) goto line_1190;

    bc_print_str("SHOT WENT");
    bc_print_num_semi(d1);
    bc_print_str("YARDS.  IT'S");
    bc_print_num_semi(d2);
    bc_print_str_ln("YARDS FROM THE CUP.");
    bc_print_str("BALL IS");
    bc_print_num_semi(bc_int(o));
    bc_print_str("YARDS OFF LINE... IN ");
    print_hazard(l[x]);
    goto line_620;

line_620:
    if (a_shown == 0) {
        bc_print_str_ln("SELECTION OF CLUBS");
        bc_print_str_ln("YARDAGE DESIRED                       SUGGESTED CLUBS");
        bc_print_str_ln("200 TO 280 YARDS                           1 TO 4");
        bc_print_str_ln("100 TO 200 YARDS                          19 TO 13");
        bc_print_str_ln("  0 TO 100 YARDS                          29 TO 23");
        a_shown = 1;
    }
line_629:
    bc_print_str("WHAT CLUB DO YOU CHOOSE");
    c = (int)bc_input_num_default();
    bc_print_ln();

    if (c < 1 || c > 29) goto line_690;
    if (c > 4) goto line_710;
    if (l[0] <= 5) goto line_740;
    if (c == 14 || c == 23) goto line_740;
    goto line_690;

line_690:
    bc_print_str_ln("THAT CLUB IS NOT IN THE BAG.");
    bc_print_ln();
    goto line_629;

line_710:
    if (c < 12) goto line_690;
    c = c - 6;
    if (l[0] <= 5) goto line_740;
    if (c == 14 || c == 23) goto line_740;
    goto line_690;

line_740:
    s1 = s1 + 1;
    w = 1;

    if (c > 13) {
        bc_print_str_ln("NOW GAUGE YOUR DISTANCE BY A PERCENTAGE (1 TO 100)");
        bc_print_str("OF A FULL SWING");
        w = bc_input_num_default();
        w = w / 100.0;
        bc_print_ln();
        if (w > 1) {
            s1 = s1 - 1;
            goto line_690;
        }
        if (l[0] == 5) goto line_1280;
        if (c == 14) goto line_760;
        c = c - 10;
    }

    if ((f % 3) == 0) {
        if (s2 + q + (10 * (f - 1) / 18) < (f - 1) * (72 + ((h + 1) / 0.85)) / 18) {
            q = q + 1;
            if ((s1 % 2) == 1) {
                if (d < 95) goto line_862;
                bc_print_str("BALL HIT TREE - BOUNCED INTO ROUGH");
                bc_print_num_semi(d - 75);
                bc_print_str_ln("YARDS FROM HOLE.");
                d = d - 75;
                goto line_620;
            }
            goto line_862;
        }
    }

    if (c < 4 && l[0] == 2) goto line_862;

line_760:
    if (s1 > 7 && d < 200) goto line_1300;

    d1 = bc_int(((30 - h) * 2.5 + 187 - ((30 - h) * 0.25 + 15) * c / 2) + 25 * bc_rnd());
    d1 = bc_int(d1 * w);

    if (t == 2) {
        d1 = bc_int(0.85 * d1);
    }

line_830:
    o = (bc_rnd() / 0.8) * (2 * h + 16) * bc_abs(bc_tan(d1 * 0.0035));
    d2 = bc_int(bc_sqr(o * o + bc_abs(d - d1) * bc_abs(d - d1)));

    if (d - d1 >= 0) goto line_890;
    if (d2 >= 20) {
        bc_print_str_ln("TOO MUCH CLUB. YOU'RE PAST THE HOLE.");
    }

line_890:
    b = d;
    d = d2;

    if (d2 > 27) {
        if (o >= 30 && j == 0) {
            if (t == 0) {
                s9 = (s2 + 1) / 15.0;
                if (bc_int(s9) != s9) {
                    bc_print_str("YOU HOOKED- ");
                    l[0] = l[2];
                    if (o > 45) bc_print_str_ln("BADLY.");
                    goto line_320;
                }
            }
            s9 = (s2 + 1) / 15.0;
            if (bc_int(s9) == s9 && t > 0) {
                bc_print_str("YOU HOOKED- ");
                l[0] = l[2];
                if (o > 45) bc_print_str_ln("BADLY.");
                goto line_320;
            }
            bc_print_str("YOU SLICED- ");
            l[0] = l[1];
            if (o > 45) bc_print_str_ln("BADLY.");
            goto line_320;
        }
        goto line_1150;
    }

    if (d2 > 20) {
        l[0] = 5;  /* In trap */
        goto line_320;
    }

    if (d2 > 0.5) {
        l[0] = 8;  /* On green */
        d2 = bc_int(d2 * 3);
        goto line_1380;
    }

    l[0] = 9;  /* Holed */
    goto line_1470;

line_862:
    bc_print_str_ln("YOU DUBBED IT.");
    d1 = 35;
    goto line_830;

line_1150:
    l[0] = 1;  /* Fairway */
    goto line_320;

line_1190:
    if (l[0] > 6) {
        bc_print_str_ln("YOUR SHOT WENT OUT OF BOUNDS.");
    } else {
        bc_print_str_ln("YOUR SHOT WENT INTO THE WATER.");
    }
    s1 = s1 + 1;
    bc_print_str_ln("PENALTY STROKE ASSESSED.  HIT FROM PREVIOUS LOCATION.");
    j = j + 1;
    l[0] = 1;
    d = b;
    goto line_620;

line_1280:
    if (t == 3) {
        if (bc_rnd() <= n) {
            n = n * 0.2;
            bc_print_str_ln("SHOT DUBBED, STILL IN TRAP.");
            goto line_620;
        }
        n = 0.8;
    }

line_1300:
    d2 = 1 + (3 * bc_int((80.0 / (40 - h)) * bc_rnd()));
    goto line_1380;

line_1380:
    bc_print_str("ON GREEN,");
    bc_print_num_semi(d2);
    bc_print_str_ln("FEET FROM THE PIN.");
    bc_print_str("CHOOSE YOUR PUTT POTENCY (1 TO 13):");
    i = (int)bc_input_num_default();
    s1 = s1 + 1;

    if (s1 + 1 - p > (h * 0.072) + 2) goto line_1470;
    if (k > 2) goto line_1470;
    k = k + 1;

    if (t == 4) {
        d2 = d2 - i * (4 + 1 * bc_rnd()) + 1;
    } else {
        d2 = d2 - i * (4 + 2 * bc_rnd()) + 1.5;
    }

    if (d2 < -2) {
        bc_print_str_ln("PASSED BY CUP.");
        d2 = -d2;
        d2 = bc_int(d2);
        goto line_1380;
    }

    if (d2 > 2) {
        bc_print_str_ln("PUTT SHORT.");
        d2 = bc_int(d2);
        goto line_1380;
    }

line_1470:
    bc_print_str_ln("YOU HOLED IT.");
    bc_print_ln();
    f = f + 1;
    goto line_230;

line_1590:
    d = course_dist[f];
    p = course_par[f];
    l[1] = course_right[f];
    l[2] = course_left[f];
    bc_print_ln();
    bc_print_str("YOU ARE AT THE TEE OFF HOLE");
    bc_print_num_semi(f);
    bc_print_str("DISTANCE");
    bc_print_num_semi(d);
    bc_print_str("YARDS, PAR");
    bc_print_num_ln(p);
    g3 = g3 + p;

    bc_print_str("ON YOUR RIGHT IS ");
    x = 1;
    print_hazard(l[x]);

    bc_print_str("ON YOUR LEFT IS ");
    x = 2;
    print_hazard(l[x]);

    goto line_620;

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
