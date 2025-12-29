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

/* DEF FNA(A)=INT(A/4) */
static int fna(int a) {
    return bc_int((double)a / 4.0);
}

/* DEF FNB(A)=INT(A/7) */
static int fnb(double a) {
    return bc_int(a / 7.0);
}

/* Month table from DATA statement */
static int t[13] = {0, 0, 3, 3, 6, 1, 4, 6, 2, 5, 0, 3, 5};

/* Global variables for subroutine communication */
static double a8;
static int k5, k6, k7;
static int i5, i6, i7;

/* Subroutine at line 1370: Calculate time fraction */
static void sub_1370(double f) {
    int k1;

    k1 = bc_int(f * a8);
    i5 = bc_int((double)k1 / 365.0);
    k1 = k1 - (i5 * 365);
    i6 = bc_int((double)k1 / 30.0);
    i7 = k1 - (i6 * 30);

    k5 = k5 - i5;
    k6 = k6 - i6;
    k7 = k7 - i7;

    if (k7 < 0) {
        k7 = k7 + 30;
        k6 = k6 - 1;
    }
    if (k6 <= 0) {
        k6 = k6 + 12;
        k5 = k5 - 1;
    }

    bc_print_num_semi(i5);
    bc_print_num_semi(i6);
    bc_print_num_ln(i7);
}

static void run_game(void) {
    int m1, d1, y1;     /* Today's date */
    int m, d, y;        /* Date of interest */
    int i1, i2;
    double a, b;
    int y2, y3;
    int t1;
    int e;
    double f;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(32);
    bc_print_str_ln("WEEKDAY");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 100-120: Description */
    bc_print_str_ln("WEEKDAY IS A COMPUTER DEMONSTRATION THAT");
    bc_print_str_ln("GIVES FACTS ABOUT A DATE OF INTEREST TO YOU.");
    bc_print_ln();

    /* Lines 130-140: Get today's date */
    bc_print_str("ENTER TODAY'S DATE IN THE FORM: 3,24,1979  ");
    m1 = (int)bc_input_num_default();
    d1 = (int)bc_input_num_default();
    y1 = (int)bc_input_num_default();

    /* Lines 240-260: Get date of interest */
    bc_print_str("ENTER DAY OF BIRTH (OR OTHER DAY OF INTEREST)");
    m = (int)bc_input_num_default();
    d = (int)bc_input_num_default();
    y = (int)bc_input_num_default();
    bc_print_ln();

    /* Line 270 */
    i1 = bc_int((double)(y - 1500) / 100.0);

    /* Lines 280-290: Check for date before current calendar */
    if (y - 1582 < 0) {
        bc_print_str_ln("NOT PREPARED TO GIVE DAY OF WEEK PRIOR TO MDLXXXII. ");
        goto line_1140;
    }

    /* Lines 300-350: Calculate day of week */
    a = (double)i1 * 5.0 + (double)(i1 + 3) / 4.0;
    i2 = bc_int(a - fnb(a) * 7.0);
    y2 = bc_int((double)y / 100.0);
    y3 = bc_int((double)y - (double)y2 * 100.0);
    a = (double)y3 / 4.0 + (double)y3 + (double)d + (double)t[m] + (double)i2;
    b = bc_int(a - fnb(a) * 7.0) + 1;

    /* Lines 360-460: Leap year adjustment for Jan/Feb */
    if (m <= 2) {
        if (y3 == 0) {
            /* Line 440-460 */
            int temp_a = i1 - 1;
            t1 = bc_int((double)temp_a - fna(temp_a) * 4.0);
            if (t1 == 0) {
                if (b == 0) b = 6;
                b = b - 1;
            }
        } else {
            /* Lines 380-430 */
            t1 = bc_int((double)y - fna(y) * 4.0);
            if (t1 == 0) {
                if (b == 0) b = 6;
                b = b - 1;
            }
        }
    }

    /* Lines 470-480 */
    if (b == 0) b = 7;

    /* Lines 490-560: Print date and verb tense */
    if ((y1 * 12 + m1) * 31 + d1 < (y * 12 + m) * 31 + d) {
        /* Future date */
        bc_print_num_semi(m);
        bc_print_str("/");
        bc_print_num_semi(d);
        bc_print_str("/");
        bc_print_num_semi(y);
        bc_print_str(" WILL BE A ");
    } else if ((y1 * 12 + m1) * 31 + d1 == (y * 12 + m) * 31 + d) {
        /* Today */
        bc_print_num_semi(m);
        bc_print_str("/");
        bc_print_num_semi(d);
        bc_print_str("/");
        bc_print_num_semi(y);
        bc_print_str(" IS A ");
    } else {
        /* Past date */
        bc_print_num_semi(m);
        bc_print_str("/");
        bc_print_num_semi(d);
        bc_print_str("/");
        bc_print_num_semi(y);
        bc_print_str(" WAS A ");
    }

    /* Lines 570-700: Print day of week */
    if ((int)b == 1) {
        bc_print_str_ln("SUNDAY.");
    } else if ((int)b == 2) {
        bc_print_str_ln("MONDAY.");
    } else if ((int)b == 3) {
        bc_print_str_ln("TUESDAY.");
    } else if ((int)b == 4) {
        bc_print_str_ln("WEDNESDAY.");
    } else if ((int)b == 5) {
        bc_print_str_ln("THURSDAY.");
    } else if ((int)b == 6) {
        /* Friday - check for 13th */
        if (d == 13) {
            bc_print_str_ln("FRIDAY THE THIRTEENTH---BEWARE!");
        } else {
            bc_print_str_ln("FRIDAY.");
        }
    } else if ((int)b == 7) {
        bc_print_str_ln("SATURDAY.");
    }

    /* Line 710: If today, skip age calculation */
    if ((y1 * 12 + m1) * 31 + d1 == (y * 12 + m) * 31 + d) {
        goto line_1120;
    }

    /* Lines 720-810: Calculate age */
    i5 = y1 - y;
    bc_print_ln();
    i6 = m1 - m;
    i7 = d1 - d;

    if (i7 < 0) {
        i6 = i6 - 1;
        i7 = i7 + 30;
    }
    if (i6 < 0) {
        i5 = i5 - 1;
        i6 = i6 + 12;
    }

    /* Line 820: Check for future date */
    if (i5 < 0) {
        goto line_1140;
    }

    /* Lines 830-840: Happy birthday check */
    if (i7 == 0 && i6 == 0) {
        bc_print_str_ln("***HAPPY BIRTHDAY***");
    }

    /* Lines 850-860: Print age header and value */
    bc_print_str(" ");
    bc_print_str(",");
    bc_print_str(" ");
    bc_print_str(",");
    bc_print_str("YEARS");
    bc_print_str(",");
    bc_print_str("MONTHS");
    bc_print_str(",");
    bc_print_str_ln("DAYS");

    bc_print_str(" ");
    bc_print_str(",");
    bc_print_str(" ");
    bc_print_str(",");
    bc_print_str("-----");
    bc_print_str(",");
    bc_print_str("------");
    bc_print_str(",");
    bc_print_str_ln("----");

    bc_print_str("YOUR AGE (IF BIRTHDATE) ");
    bc_print_num_semi(i5);
    bc_print_num_semi(i6);
    bc_print_num_ln(i7);

    /* Lines 870-900: Calculate total days lived and store original age */
    a8 = (double)(i5 * 365) + (double)(i6 * 30) + (double)i7 + bc_int((double)i6 / 2.0);
    k5 = i5;
    k6 = i6;
    k7 = i7;

    /* Line 920: Calculate retirement year */
    e = y + 65;

    /* Lines 940-960: Time spent sleeping (35%) */
    f = 0.35;
    bc_print_str("YOU HAVE SLEPT ");
    sub_1370(f);

    /* Lines 970-990: Time spent eating (17%) */
    f = 0.17;
    bc_print_str("YOU HAVE EATEN ");
    sub_1370(f);

    /* Lines 1000-1080: Time spent working/playing (23%) */
    f = 0.23;
    if (k5 > 3) {
        if (k5 > 9) {
            bc_print_str("YOU HAVE WORKED/PLAYED");
        } else {
            bc_print_str("YOU HAVE PLAYED/STUDIED");
        }
    } else {
        bc_print_str("YOU HAVE PLAYED");
    }
    sub_1370(f);

    /* Lines 1530-1570: Adjust k6 if 12 */
    if (k6 == 12) {
        k5 = k5 + 1;
        k6 = 0;
    }

    /* Lines 1090-1110: Relaxation time and retirement */
    bc_print_str("YOU HAVE RELAXED ");
    bc_print_num_semi(k5);
    bc_print_num_semi(k6);
    bc_print_num_ln(k7);
    bc_print_ln();
    bc_tab(16);
    bc_print_str("***  YOU MAY RETIRE IN");
    bc_print_num_semi(e);
    bc_print_str_ln(" ***");

line_1120:
    bc_print_ln();

line_1140:
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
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
