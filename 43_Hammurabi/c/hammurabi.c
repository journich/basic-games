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

/* Global variables matching BASIC variables */
static double d1;       /* Total deaths from starvation */
static double p1;       /* Average percent starved per year */
static int z;           /* Year counter */
static int p;           /* Population */
static int s;           /* Bushels in store */
static int h;           /* Harvest */
static int e;           /* Bushels eaten by rats */
static int y;           /* Yield (bushels per acre) */
static int a;           /* Acres owned */
static int i;           /* Immigrants */
static int q;           /* Plague flag / input value */
static int d;           /* Deaths this year */
static int c;           /* Random value / People fed calculation */
static double l;        /* Acres per person (final) */

/* GOSUB 710 - Not enough grain message */
static void sub_710(void) {
    bc_print_str_ln("HAMURABI:  THINK AGAIN.  YOU HAVE ONLY");
    bc_print_num_semi(s);
    bc_print_str_ln("BUSHELS OF GRAIN.  NOW THEN,");
}

/* GOSUB 720 - Not enough acres message */
static void sub_720(void) {
    bc_print_str("HAMURABI:  THINK AGAIN.  YOU OWN ONLY");
    bc_print_num_semi(a);
    bc_print_str_ln("ACRES.  NOW THEN,");
}

/* GOSUB 800 - Generate random 1-5 */
static void sub_800(void) {
    c = bc_int(bc_rnd() * 5) + 1;
}

static void run_game(void) {
    int n;

    /* Initialize the BASIC compatibility layer */
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* 10-30 - Title */
    bc_tab(32); bc_print_str_ln("HAMURABI");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    /* 80-90 - Intro */
    bc_print_str_ln("TRY YOUR HAND AT GOVERNING ANCIENT SUMERIA");
    bc_print_str_ln("FOR A TEN-YEAR TERM OF OFFICE.");
    bc_print_ln();

    /* 95-110 - Initialize game state */
    d1 = 0;
    p1 = 0;
    z = 0;
    p = 95;
    s = 2800;
    h = 3000;
    e = h - s;  /* 3000 - 2800 = 200 */
    y = 3;
    a = h / y;  /* 3000 / 3 = 1000 acres */
    i = 5;
    q = 1;

line_210:
    /* 210 - Start of year, reset deaths */
    d = 0;

line_215:
    /* 215-260 - Year report */
    bc_print_ln(); bc_print_ln();
    bc_print_str("HAMURABI:  I BEG TO REPORT TO YOU,");
    z = z + 1;
    bc_print_ln();
    bc_print_str("IN YEAR");
    bc_print_num_semi(z);
    bc_print_str(",");
    bc_print_num_semi(d);
    bc_print_str("PEOPLE STARVED,");
    bc_print_num_semi(i);
    bc_print_str_ln("CAME TO THE CITY,");
    p = p + i;

    /* 227-229 - Plague check */
    if (q > 0) goto line_230;
    p = bc_int(p / 2);
    bc_print_str_ln("A HORRIBLE PLAGUE STRUCK!  HALF THE PEOPLE DIED.");

line_230:
    bc_print_str("POPULATION IS NOW");
    bc_print_num_ln(p);
    bc_print_str("THE CITY NOW OWNS ");
    bc_print_num_semi(a);
    bc_print_str_ln("ACRES.");
    bc_print_str("YOU HARVESTED");
    bc_print_num_semi(y);
    bc_print_str_ln("BUSHELS PER ACRE.");
    bc_print_str("THE RATS ATE");
    bc_print_num_semi(e);
    bc_print_str_ln("BUSHELS.");
    bc_print_str("YOU NOW HAVE ");
    bc_print_num_semi(s);
    bc_print_str_ln("BUSHELS IN STORE.");
    bc_print_ln();

    /* 270 - Check if 10 years done */
    if (z == 11) goto line_860;

    /* 310-312 - Land price */
    c = bc_int(10 * bc_rnd());
    y = c + 17;
    bc_print_str("LAND IS TRADING AT");
    bc_print_num_semi(y);
    bc_print_str_ln("BUSHELS PER ACRE.");

line_320:
    /* 320-334 - Buy land */
    bc_print_str("HOW MANY ACRES DO YOU WISH TO BUY");
    q = (int)bc_input_num_default();
    if (q < 0) goto line_850;
    if (y * q <= s) goto line_330;
    sub_710();
    goto line_320;

line_330:
    if (q == 0) goto line_340;
    a = a + q;
    s = s - y * q;
    c = 0;
    goto line_400;

line_340:
    /* 340-350 - Sell land */
    bc_print_str("HOW MANY ACRES DO YOU WISH TO SELL");
    q = (int)bc_input_num_default();
    if (q < 0) goto line_850;
    if (q < a) goto line_350;
    sub_720();
    goto line_340;

line_350:
    a = a - q;
    s = s + y * q;
    c = 0;

line_400:
    bc_print_ln();

line_410:
    /* 410-430 - Feed people */
    bc_print_str("HOW MANY BUSHELS DO YOU WISH TO FEED YOUR PEOPLE");
    q = (int)bc_input_num_default();
    if (q < 0) goto line_850;
    if (q <= s) goto line_430;
    sub_710();
    goto line_410;

line_430:
    s = s - q;
    c = 1;
    bc_print_ln();

line_440:
    /* 440-510 - Plant crops */
    bc_print_str("HOW MANY ACRES DO YOU WISH TO PLANT WITH SEED");
    d = (int)bc_input_num_default();
    if (d == 0) goto line_511;
    if (d < 0) goto line_850;
    /* 445 - Check if enough acres */
    if (d <= a) goto line_450;
    sub_720();
    goto line_440;

line_450:
    /* 450 - Check if enough grain for seed */
    if (bc_int(d / 2) <= s) goto line_455;
    sub_710();
    goto line_440;

line_455:
    /* 455-460 - Check if enough people */
    if (d < 10 * p) goto line_510;
    bc_print_str("BUT YOU HAVE ONLY");
    bc_print_num_semi(p);
    bc_print_str_ln("PEOPLE TO TEND THE FIELDS!  NOW THEN,");
    goto line_440;

line_510:
    s = s - bc_int(d / 2);

line_511:
    sub_800();
    /* 515 - Harvest */
    y = c;
    h = d * y;
    e = 0;

    sub_800();
    /* 522 - Rats check (if c is even, rats eat grain) */
    if (bc_int(c / 2) != (double)c / 2) goto line_530;
    /* 525 - Rats eat grain */
    e = bc_int(s / c);

line_530:
    s = s - e + h;
    sub_800();
    /* 533 - Calculate immigrants */
    i = bc_int(c * (20 * a + s) / p / 100 + 1);
    /* 540 - Calculate how many people fed */
    c = bc_int(q / 20);
    /* 542 - Plague check (15% chance) */
    q = bc_int(10 * (2 * bc_rnd() - 0.3));

    /* 550 - Check starvation */
    if (p < c) goto line_210;
    /* 552 - Deaths */
    d = p - c;
    if (d > 0.45 * p) goto line_560;
    /* 553 - Calculate average starvation rate */
    p1 = ((z - 1) * p1 + d * 100.0 / p) / z;
    /* 555 - Update population and go to 215 (NOT 210) */
    p = c;
    d1 = d1 + d;
    goto line_215;

line_560:
    /* 560-567 - Too many died - impeachment */
    bc_print_ln();
    bc_print_str("YOU STARVED");
    bc_print_num_semi(d);
    bc_print_str_ln("PEOPLE IN ONE YEAR!!!");

line_565:
    bc_print_str_ln("DUE TO THIS EXTREME MISMANAGEMENT YOU HAVE NOT ONLY");
    bc_print_str_ln("BEEN IMPEACHED AND THROWN OUT OF OFFICE BUT YOU HAVE");
    bc_print_str_ln("ALSO BEEN DECLARED NATIONAL FINK!!!!");
    goto line_990;

line_850:
    /* 850-857 - Invalid input */
    bc_print_ln();
    bc_print_str_ln("HAMURABI:  I CANNOT DO WHAT YOU WISH.");
    bc_print_str_ln("GET YOURSELF ANOTHER STEWARD!!!!!");
    goto line_990;

line_860:
    /* 860-896 - End of game evaluation */
    bc_print_str("IN YOUR 10-YEAR TERM OF OFFICE,");
    bc_print_num_semi(p1);
    bc_print_str_ln("PERCENT OF THE");
    bc_print_str_ln("POPULATION STARVED PER YEAR ON THE AVERAGE, I.E. A TOTAL OF");
    bc_print_num_semi(d1);
    bc_print_str_ln("PEOPLE DIED!!");
    l = (double)a / p;
    bc_print_str_ln("YOU STARTED WITH 10 ACRES PER PERSON AND ENDED WITH");
    bc_print_num_semi(l);
    bc_print_str_ln("ACRES PER PERSON.");
    bc_print_ln();

    /* 880-896 - Evaluate performance */
    if (p1 > 33) goto line_565;
    if (l < 7) goto line_565;
    if (p1 > 10) goto line_940;
    if (l < 9) goto line_940;
    if (p1 > 3) goto line_960;
    if (l < 10) goto line_960;

    /* 900-905 - Fantastic! */
    bc_print_str_ln("A FANTASTIC PERFORMANCE!!!  CHARLEMANGE, DISRAELI, AND");
    bc_print_str_ln("JEFFERSON COMBINED COULD NOT HAVE DONE BETTER!");
    goto line_990;

line_940:
    /* 940-950 - Bad performance */
    bc_print_str_ln("YOUR HEAVY-HANDED PERFORMANCE SMACKS OF NERO AND IVAN IV.");
    bc_print_str_ln("THE PEOPLE (REMAINING) FIND YOU AN UNPLEASANT RULER, AND,");
    bc_print_str_ln("FRANKLY, HATE YOUR GUTS!!");
    goto line_990;

line_960:
    /* 960-975 - OK performance */
    bc_print_str("YOUR PERFORMANCE COULD HAVE BEEN SOMEWHAT BETTER, BUT");
    bc_print_ln();
    bc_print_str("REALLY WASN'T TOO BAD AT ALL. ");
    bc_print_num_semi(bc_int(p * 0.8 * bc_rnd()));
    bc_print_str_ln("PEOPLE");
    bc_print_str_ln("WOULD DEARLY LIKE TO SEE YOU ASSASSINATED BUT WE ALL HAVE OUR");
    bc_print_str_ln("TRIVIAL PROBLEMS.");

line_990:
    /* 990-995 - End game */
    bc_print_ln();
    for (n = 1; n <= 10; n++) {
        bc_print_str(bc_chr(7));
    }
    bc_print_str_ln("SO LONG FOR NOW.");
    bc_print_ln();

    basic_compat_cleanup();
}

/*
 * RND test mode - outputs N random numbers for comparison testing.
 * Run with: ./hammurabi --rnd-test <count>
 */
static void rnd_test_mode(int count) {
    basic_compat_init(72);

    for (int i = 0; i < count; i++) {
        bc_print_num_ln(bc_rnd());
    }

    basic_compat_cleanup();
}

int main(int argc, char *argv[]) {
    /* Check for test modes */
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
