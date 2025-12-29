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

/* Game state variables */
static double a;     /* Treasury (rallods) */
static double b;     /* Countrymen */
static double c;     /* Foreign workers */
static double d;     /* Land (sq miles) */
static int n5 = 8;   /* Term length */
static int x5 = 0;   /* Years completed */
static int x = 0;    /* Land sale explanation flag */
static double v3;    /* Tourist revenue tracking */
static int b5;       /* Deaths this year */
static double a4;    /* Treasury at start of year */

static void print_instructions(void) {
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("CONGRATULATIONS! YOU'VE JUST BEEN ELECTED PREMIER OF SETATS");
    bc_print_str_ln("DETINU, A SMALL COMMUNIST ISLAND 30 BY 70 MILES LONG. YOUR");
    bc_print_str_ln("JOB IS TO DECIDE UPON THE CONTRY'S BUDGET AND DISTRIBUTE");
    bc_print_str_ln("MONEY TO YOUR COUNTRYMEN FROM THE COMMUNAL TREASURY.");
    bc_print_str_ln("THE MONEY SYSTEM IS RALLODS, AND EACH PERSON NEEDS 100");
    bc_print_str_ln("RALLODS PER YEAR TO SURVIVE. YOUR COUNTRY'S INCOME COMES");
    bc_print_str_ln("FROM FARM PRODUCE AND TOURISTS VISITING YOUR MAGNIFICENT");
    bc_print_str_ln("FORESTS, HUNTING, FISHING, ETC. HALF YOUR LAND IS FARM LAND");
    bc_print_str_ln("WHICH ALSO HAS AN EXCELLENT MINERAL CONTENT AND MAY BE SOLD");
    bc_print_str_ln("TO FOREIGN INDUSTRY (STRIP MINING) WHO IMPORT AND SUPPORT");
    bc_print_str_ln("THEIR OWN WORKERS. CROPS COST BETWEEN 10 AND 15 RALLODS PER");
    bc_print_str_ln("SQUARE MILE TO PLANT.");
    bc_print_str("YOUR GOAL IS TO COMPLETE YOUR");
    bc_print_num_semi(n5);
    bc_print_str_ln("YEAR TERM OF OFFICE.");
    bc_print_str_ln("GOOD LUCK!");
}

static void game_over(void) {
    bc_print_ln();
    bc_print_ln();
}

static void run_game(void) {
    const char *z_str;
    double w;         /* Land price */
    double v9;        /* Planting cost */
    double h;         /* Land to sell */
    double i_val;     /* Money to distribute */
    double j;         /* Land to plant */
    double k;         /* Pollution control spending */
    double u1;        /* Planting cost total */
    double f1;        /* Pollution deaths */
    double c1;        /* New workers */
    double p1;        /* Population change */
    double u2;        /* Crop loss */
    double q;         /* Crop revenue */
    double v1, v2;    /* Tourist calculations */
    double g1, m6;    /* Random event selectors */

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 1-3: Title */
    bc_tab(34);
    bc_print_str_ln("KING");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 4-10: Instructions prompt */
    bc_print_str("DO YOU WANT INSTRUCTIONS");
    z_str = bc_input_str_default();

    if (z_str[0] == 'N' || z_str[0] == 'n') {
        goto line_47;
    }
    if (strcmp(z_str, "AGAIN") == 0 || strcmp(z_str, "again") == 0) {
        goto line_1960;
    }

    print_instructions();

line_47:
    bc_print_ln();

    /* Lines 50-65: Initialize game state */
    a = bc_int(60000.0 + (1000.0 * bc_rnd()) - (1000.0 * bc_rnd()));
    b = bc_int(500.0 + (10.0 * bc_rnd()) - (10.0 * bc_rnd()));
    d = 2000;
    c = 0;
    x5 = 0;
    v3 = 0;

line_100:
    /* Lines 100-162: Display status */
    w = bc_int(10.0 * bc_rnd() + 95.0);
    bc_print_ln();
    bc_print_str("YOU NOW HAVE ");
    bc_print_num_semi(a);
    bc_print_str_ln(" RALLODS IN THE TREASURY.");
    bc_print_num_semi(bc_int(b));
    bc_print_str("COUNTRYMEN, ");
    v9 = bc_int(((bc_rnd() / 2.0) * 10.0 + 10.0));
    if (c != 0) {
        bc_print_num_semi(bc_int(c));
        bc_print_str("FOREIGN WORKERS, ");
    }
    bc_print_str("AND");
    bc_print_num_semi(bc_int(d));
    bc_print_str_ln("SQ. MILES OF LAND.");
    bc_print_str("THIS YEAR INDUSTRY WILL BUY LAND FOR");
    bc_print_num_semi(w);
    bc_print_str_ln("RALLODS PER SQUARE MILE.");
    bc_print_str("LAND CURRENTLY COSTS");
    bc_print_num_semi(v9);
    bc_print_str_ln("RALLODS PER SQUARE MILE TO PLANT.");
    bc_print_ln();

line_200:
    /* Lines 200-299: Sell land */
    bc_print_str("HOW MANY SQUARE MILES DO YOU WISH TO SELL TO INDUSTRY");
    h = bc_input_num_default();
    if (h < 0) goto line_200;
    if (h <= d - 1000) goto line_300;
    bc_print_str("***  THINK AGAIN. YOU ONLY HAVE");
    bc_print_num_semi(d - 1000);
    bc_print_str_ln("SQUARE MILES OF FARM LAND.");
    if (x != 0) goto line_200;
    bc_print_ln();
    bc_print_str_ln("(FOREIGN INDUSTRY WILL ONLY BUY FARM LAND BECAUSE");
    bc_print_str_ln("FOREST LAND IS UNECONOMICAL TO STRIP MINE DUE TO TREES,");
    bc_print_str_ln("THICKER TOP SOIL, ETC.)");
    x = 1;
    goto line_200;

line_300:
    d = bc_int(d - h);
    a = bc_int(a + (h * w));

line_320:
    /* Lines 320-399: Distribute money */
    bc_print_str("HOW MANY RALLODS WILL YOU DISTRIBUTE AMONG YOUR COUNTRYMEN");
    i_val = bc_input_num_default();
    if (i_val < 0) goto line_320;
    if (i_val < a) goto line_400;
    if (i_val == a) {
        j = 0;
        k = 0;
        a = 0;
        goto line_1000;
    }
    bc_print_str("   THINK AGAIN. YOU'VE ONLY");
    bc_print_num_semi(a);
    bc_print_str_ln(" RALLODS IN THE TREASURY");
    goto line_320;

line_400:
    a = bc_int(a - i_val);

line_410:
    /* Lines 410-499: Plant crops */
    bc_print_str("HOW MANY SQUARE MILES DO YOU WISH TO PLANT");
    j = bc_input_num_default();
    if (j < 0) goto line_410;
    if (j > b * 2) {
        bc_print_str_ln("   SORRY, BUT EACH COUNTRYMAN CAN ONLY PLANT 2 SQ. MILES.");
        goto line_410;
    }
    if (j > d - 1000) {
        bc_print_str("   SORRY, BUT YOU'VE ONLY");
        bc_print_num_semi(d - 1000);
        bc_print_str_ln("SQ. MILES OF FARM LAND.");
        goto line_410;
    }
    u1 = bc_int(j * v9);
    if (u1 < a) goto line_500;
    if (u1 == a) {
        k = 0;
        a = 0;
        goto line_1000;
    }
    bc_print_str("   THINK AGAIN. YOU'VE ONLY");
    bc_print_num_semi(a);
    bc_print_str_ln(" RALLODS LEFT IN THE TREASURY.");
    goto line_410;

line_500:
    a = a - u1;

line_510:
    /* Lines 510-550: Pollution control */
    bc_print_str("HOW MANY RALLODS DO YOU WISH TO SPEND ON POLLUTION CONTROL");
    k = bc_input_num_default();
    if (k < 0) goto line_510;
    if (k <= a) goto line_1000;
    bc_print_str("   THINK AGAIN. YOU ONLY HAVE ");
    bc_print_num_semi(a);
    bc_print_str_ln(" RALLODS REMAINING.");
    goto line_510;

line_1000:
    /* Lines 600-618: Check for quit */
    if (h == 0 && i_val == 0 && j == 0 && k == 0) {
        bc_print_ln();
        bc_print_str_ln("GOODBYE.");
        bc_print_str_ln("(IF YOU WISH TO CONTINUE THIS GAME AT A LATER DATE, ANSWER");
        bc_print_str_ln("'AGAIN' WHEN ASKED IF YOU WANT INSTRUCTIONS AT THE START");
        bc_print_str_ln("OF THE GAME).");
        goto line_end;
    }

    /* Lines 1002-1020: Process year */
    bc_print_ln();
    bc_print_ln();
    a = bc_int(a - k);
    a4 = a;

    /* Lines 1100-1120: Starvation check */
    if (bc_int(i_val / 100.0 - b) < 0) {
        if (i_val / 100.0 < 50) goto line_1700;
        bc_print_num_semi(bc_int(b - (i_val / 100.0)));
        bc_print_str_ln("COUNTRYMEN DIED OF STARVATION");
    }

    /* Lines 1120-1140: Pollution deaths */
    f1 = bc_int(bc_rnd() * (2000.0 - d));
    if (k >= 25) {
        f1 = bc_int(f1 / (k / 25.0));
    }
    if (f1 > 0) {
        bc_print_num_semi(f1);
        bc_print_str_ln("COUNTRYMEN DIED OF CARBON-MONOXIDE AND DUST INHALATION");
    }

    /* Lines 1150-1194: Funeral expenses */
    if (bc_int((i_val / 100.0) - b) < 0) {
        bc_print_str("   YOU WERE FORCED TO SPEND");
        bc_print_num_semi(bc_int((f1 + (b - (i_val / 100.0))) * 9.0));
        bc_print_str_ln("RALLODS ON FUNERAL EXPENSES");
        b5 = bc_int(f1 + (b - (i_val / 100.0)));
        a = bc_int(a - ((f1 + (b - (i_val / 100.0))) * 9.0));
    } else if (f1 > 0) {
        bc_print_str("   YOU WERE FORCED TO SPEND ");
        bc_print_num_semi(bc_int(f1 * 9.0));
        bc_print_str_ln("RALLODS ON FUNERAL EXPENSES.");
        b5 = (int)f1;
        a = bc_int(a - (f1 * 9.0));
    } else {
        b5 = 0;
    }

    if (a < 0) {
        bc_print_str_ln("   INSUFFICIENT RESERVES TO COVER COST - LAND WAS SOLD");
        d = bc_int(d + (a / w));
        a = 0;
    }
    b = bc_int(b - b5);

    /* Lines 1200-1292: Immigration/emigration */
    c1 = 0;
    if (h != 0) {
        c1 = bc_int(h + (bc_rnd() * 10.0) - (bc_rnd() * 20.0));
        if (c <= 0) {
            c1 = c1 + 20;
        }
        bc_print_num_semi(c1);
        bc_print_str("WORKERS CAME TO THE COUNTRY AND");
    }

    p1 = bc_int(((i_val / 100.0 - b) / 10.0) + (k / 25.0) - ((2000.0 - d) / 50.0) - (f1 / 2.0));
    bc_print_num_semi(bc_abs(p1));
    bc_print_str("COUNTRYMEN ");
    if (p1 >= 0) {
        bc_print_str("CAME TO");
    } else {
        bc_print_str("LEFT");
    }
    bc_print_str_ln(" THE ISLAND.");
    b = bc_int(b + p1);
    c = bc_int(c + c1);

    /* Lines 1305-1390: Harvest */
    u2 = bc_int(((2000.0 - d) * ((bc_rnd() + 1.5) / 2.0)));
    if (c != 0) {
        bc_print_str("OF ");
        bc_print_num_semi(bc_int(j));
        bc_print_str("SQ. MILES PLANTED,");
    }
    if (j <= u2) {
        u2 = j;
    }
    bc_print_str(" YOU HARVESTED ");
    bc_print_num_semi(bc_int(j - u2));
    bc_print_str_ln("SQ. MILES OF CROPS.");

    if (u2 != 0 && x5 < 2) {
        bc_print_str("   (DUE TO ");
        if (x5 != 0) {
            bc_print_str("INCREASED ");
        }
        bc_print_str_ln("AIR AND WATER POLLUTION FROM FOREIGN INDUSTRY.)");
    }

    q = bc_int((j - u2) * (w / 2.0));
    bc_print_str("MAKING");
    bc_print_num_semi(bc_int(q));
    bc_print_str_ln("RALLODS.");
    a = bc_int(a + q);

    /* Lines 1400-1482: Tourist trade */
    v1 = bc_int(((b - p1) * 22.0) + (bc_rnd() * 500.0));
    v2 = bc_int((2000.0 - d) * 15.0);
    bc_print_str(" YOU MADE");
    bc_print_num_semi(bc_abs(bc_int(v1 - v2)));
    bc_print_str_ln("RALLODS FROM TOURIST TRADE.");

    if (v2 != 0 && v1 - v2 < v3) {
        bc_print_str("   DECREASE BECAUSE ");
        g1 = 10.0 * bc_rnd();
        if (g1 <= 2) {
            bc_print_str_ln("FISH POPULATION HAS DWINDLED DUE TO WATER POLLUTION.");
        } else if (g1 <= 4) {
            bc_print_str_ln("AIR POLLUTION IS KILLING GAME BIRD POPULATION.");
        } else if (g1 <= 6) {
            bc_print_str_ln("MINERAL BATHS ARE BEING RUINED BY WATER POLLUTION.");
        } else if (g1 <= 8) {
            bc_print_str_ln("UNPLEASANT SMOG IS DISCOURAGING SUN BATHERS.");
        } else {
            bc_print_str_ln("HOTELS ARE LOOKING SHABBY DUE TO SMOG GRIT.");
        }
    }
    v3 = bc_int(a + v3);
    a = bc_int(a + v3);

    /* Lines 1500-1545: End-of-year checks */
    if (b5 > 200) goto line_1600;
    if (b < 343) goto line_1700;
    if ((a4 / 100.0) > 5) {
        if (b5 - f1 >= 2) goto line_1515;
        goto line_1800;
    }
line_1515:
    if (c > b) goto line_1550;
    if (n5 - 1 == x5) goto line_1900;
    goto line_2000;

line_1550:
    /* Lines 1550-1596: Foreign worker revolt */
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("THE NUMBER OF FOREIGN WORKERS HAS EXCEEDED THE NUMBER");
    bc_print_str_ln("OF COUNTRYMEN. AS A MINORITY, THEY HAVE REVOLTED AND");
    bc_print_str_ln("TAKEN OVER THE COUNTRY.");
    if (bc_rnd() <= 0.5) {
        bc_print_str_ln("YOU HAVE BEEN ASSASSINATED.");
    } else {
        bc_print_str_ln("YOU HAVE BEEN THROWN OUT OF OFFICE AND ARE NOW");
        bc_print_str_ln("RESIDING IN PRISON.");
    }
    game_over();
    goto line_end;

line_1600:
    /* Lines 1600-1692: Mass death ending */
    bc_print_ln();
    bc_print_ln();
    bc_print_num_semi(b5);
    bc_print_str_ln("COUNTRYMEN DIED IN ONE YEAR!!!!!");
    bc_print_str_ln("DUE TO THIS EXTREME MISMANAGEMENT, YOU HAVE NOT ONLY");
    bc_print_str_ln("BEEN IMPEACHED AND THROWN OUT OF OFFICE, BUT YOU");
    m6 = bc_int(bc_rnd() * 10.0);
    if (m6 <= 3) {
        bc_print_str_ln("ALSO HAD YOUR LEFT EYE GOUGED OUT!");
    } else if (m6 <= 6) {
        bc_print_str_ln("HAVE ALSO GAINED A VERY BAD REPUTATION.");
    } else {
        bc_print_str_ln("HAVE ALSO BEEN DECLARED NATIONAL FINK.");
    }
    game_over();
    goto line_end;

line_1700:
    /* Lines 1700-1730: Population collapse */
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("OVER ONE THIRD OF THE POPULTATION HAS DIED SINCE YOU");
    bc_print_str_ln("WERE ELECTED TO OFFICE. THE PEOPLE (REMAINING)");
    bc_print_str_ln("HATE YOUR GUTS.");
    goto line_1550;

line_1800:
    /* Lines 1800-1850: Money hoarding ending */
    bc_print_ln();
    bc_print_str_ln("MONEY WAS LEFT OVER IN THE TREASURY WHICH YOU DID");
    bc_print_str_ln("NOT SPEND. AS A RESULT, SOME OF YOUR COUNTRYMEN DIED");
    bc_print_str_ln("OF STARVATION. THE PUBLIC IS ENRAGED AND YOU HAVE");
    bc_print_str_ln("BEEN FORCED TO EITHER RESIGN OR COMMIT SUICIDE.");
    bc_print_str_ln("THE CHOICE IS YOURS.");
    bc_print_str_ln("IF YOU CHOOSE THE LATTER, PLEASE TURN OFF YOUR COMPUTER");
    bc_print_str_ln("BEFORE PROCEEDING.");
    game_over();
    goto line_end;

line_1900:
    /* Lines 1900-1950: Victory! */
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("CONGRATULATIONS!!!!!!!!!!!!!!!!!!");
    bc_print_str("YOU HAVE SUCCESFULLY COMPLETED YOUR");
    bc_print_num_semi(n5);
    bc_print_str_ln("YEAR TERM");
    bc_print_str_ln("OF OFFICE. YOU WERE, OF COURSE, EXTREMELY LUCKY, BUT");
    bc_print_str_ln("NEVERTHELESS, IT'S QUITE AN ACHIEVEMENT. GOODBYE AND GOOD");
    bc_print_str_ln("LUCK - YOU'LL PROBABLY NEED IT IF YOU'RE THE TYPE THAT");
    bc_print_str_ln("PLAYS THIS GAME.");
    game_over();
    goto line_end;

line_1960:
    /* Lines 1960-1998: Resume game */
    bc_print_str("HOW MANY YEARS HAD YOU BEEN IN OFFICE WHEN INTERRUPTED");
    x5 = (int)bc_input_num_default();
    if (x5 < 0) goto line_end;
    if (x5 >= 8) {
        bc_print_str("   COME ON, YOUR TERM IN OFFICE IS ONLY");
        bc_print_num_semi(n5);
        bc_print_str_ln("YEARS.");
        goto line_1960;
    }
    bc_print_str("HOW MUCH DID YOU HAVE IN THE TREASURY");
    a = bc_input_num_default();
    if (a < 0) goto line_end;
    bc_print_str("HOW MANY COUNTRYMEN");
    b = bc_input_num_default();
    if (b < 0) goto line_end;
    bc_print_str("HOW MANY WORKERS");
    c = bc_input_num_default();
    if (c < 0) goto line_end;
line_1990:
    bc_print_str("HOW MANY SQUARE MILES OF LAND");
    d = bc_input_num_default();
    if (d < 0) goto line_end;
    if (d > 2000 || d <= 1000) {
        bc_print_str_ln("   COME ON, YOU STARTED WITH 1000 SQ. MILES OF FARM LAND");
        bc_print_str_ln("   AND 10,000 SQ. MILES OF FOREST LAND.");
        goto line_1990;
    }
    goto line_100;

line_2000:
    /* Line 2000: Advance year */
    x5 = x5 + 1;
    b5 = 0;
    goto line_100;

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
