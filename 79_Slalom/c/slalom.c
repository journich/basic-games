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

/* DATA values: maximum speeds for each gate (25 values) */
static const char *data_values[] = {
    "14", "18", "26", "29", "18", "25", "28", "32", "29", "20",
    "29", "29", "25", "21", "26", "29", "20", "21", "20", "18",
    "26", "25", "33", "31", "22"
};

/* Global variables matching BASIC */
static int v;           /* Number of gates */
static double a;        /* Skill level (1-3) */
static double t;        /* Time elapsed */
static double s;        /* Current speed */
static double s1;       /* Saved speed */
static double q;        /* Current gate max speed */
static int o;           /* Gate counter (loop variable) */
static double o1;       /* Option selected */
static double m;        /* Time per gate (for medal calculation) */
static char a_str[256]; /* Input string */
static char b_str[256]; /* Yes/No input string */
static double g[2];     /* Gold medals count */
static double s_arr[2]; /* Silver medals count */
static double b_arr[2]; /* Bronze medals count */

/* Forward declarations for subroutines */
static int sub_990(void);  /* Option handler, returns 0 to continue, non-zero for special handling */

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
    bc_data_init(data_values, 25);

    /* Initialize medal counts */
    g[1] = 0;
    s_arr[1] = 0;
    b_arr[1] = 0;

    /* Line 10-30: Title */
    bc_tab(33);
    bc_print_str_ln("SLALOM");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

line_310:
    /* Line 310-400: Get number of gates */
    bc_print_str("HOW MANY GATES DOES THIS COURSE HAVE (1 TO 25)");
    v = (int)bc_input_num_default();
    if (v > 25) goto line_360;
    if (v < 1) goto line_390;
    goto line_1440;

line_360:
    bc_print_str_ln("25 IS THE LIMIT.");
    v = 25;
    goto line_1440;

line_390:
    bc_print_str_ln("TRY AGAIN,");
    goto line_310;

line_410:
    /* Line 410-470: Get skill rating */
    bc_print_str("RATE YOURSELF AS A SKIER, (1=WORST, 3=BEST)");
    a = bc_input_num_default();
    if (a < 1) goto line_460;
    if (a > 3) goto line_460;
    goto line_480;

line_460:
    bc_print_str_ln("THE BOUNDS ARE 1-3");
    goto line_410;

line_480:
    /* Line 480-520: Start the race */
    bc_print_str("THE STARTER COUNTS DOWN...5...4...3...2...1...GO!");
    /* Line 490: REM */
    t = 0;
    s = bc_int(bc_rnd() * (18 - 9) + 9);
    bc_print_ln();
    bc_print_str_ln("YOU'RE OFF!");

    /* Line 530-670: Main gate loop */
    for (o = 1; o <= v; o++) {
        q = bc_read_num();
        bc_print_ln();
line_555:
        bc_print_str("HERE COMES GATE #");
        bc_print_str(bc_str(o));
        bc_print_str_ln(":");
line_560:
        bc_print_num_semi(s);
        bc_print_str_ln("M.P.H.");
        s1 = s;
line_580:
        bc_print_str("OPTION");
        o1 = bc_input_num_default();
        if (o1 == 0) goto line_970;
        if (o1 > 8) goto line_1420;
        if (o1 < 1) goto line_1420;

        /* GOSUB 990 - handle option */
        {
            int result = sub_990();
            if (result == 1) goto line_1390;  /* Speed too low */
            if (result == 2) goto line_740;   /* Wiped out or caught cheating */
            /* result == 0: continue normally */
        }

        if (s < 7) goto line_1390;
        t = t + (q - s + 1);
        if (s > q) goto line_1630;
        /* NEXT O */
    }

    /* Line 680-690: Finish */
    bc_print_ln();
    bc_print_str("YOU TOOK");
    bc_print_num_semi(t + bc_rnd());
    bc_print_str_ln("SECONDS.");
    m = t;
    m = m / v;
    if (m < 1.5 - (a * 0.1)) goto line_1650;
    if (m < 2.9 - (a * 0.1)) goto line_1680;
    if (m < 4.4 - (a * 0.01)) goto line_1710;

line_740:
    /* Line 740-800: Ask to race again */
    bc_print_ln();
    bc_print_str("DO YOU WANT TO RACE AGAIN");
    strcpy(b_str, bc_input_str_default());
    /* Line 760: REM */
    if (strcmp(b_str, "NO") == 0) goto line_1740;
    if (strcmp(b_str, "YES") == 0) goto line_480;
    bc_print_str_ln("PLEASE TYPE 'YES' OR 'NO'");
    goto line_740;

line_810:
    /* Line 810: STOP - should not reach here in normal flow */
    basic_compat_cleanup();
    return 0;

line_820:
    /* Line 820-960: Instructions */
    bc_print_ln();
    bc_print_str_ln("*** SLALOM: THIS IS THE 1976 WINTER OLYMPIC GIANT SLALOM.  YOU ARE");
    bc_print_str_ln("            THE AMERICAN TEAM'S ONLY HOPE OF A GOLD MEDAL.");
    bc_print_ln();
    bc_print_str_ln("     0 -- TYPE THIS IF YOU WANT TO SEE HOW LONG YOU'VE TAKEN.");
    bc_print_str_ln("     1 -- TYPE THIS IF YOU WANT TO SPEED UP A LOT.");
    bc_print_str_ln("     2 -- TYPE THIS IF YOU WANT TO SPEED UP A LITTLE.");
    bc_print_str_ln("     3 -- TYPE THIS IF YOU WANT TO SPEED UP A TEENSY.");
    bc_print_str_ln("     4 -- TYPE THIS IF YOU WANT TO KEEP GOING THE SAME SPEED.");
    bc_print_str_ln("     5 -- TYPE THIS IF YOU WANT TO CHECK A TEENSY.");
    bc_print_str_ln("     6 -- TYPE THIS IF YOU WANT TO CHECK A LITTLE.");
    bc_print_str_ln("     7 -- TYPE THIS IF YOU WANT TO CHECK A LOT.");
    bc_print_str_ln("     8 -- TYPE THIS IF YOU WANT TO CHEAT AND TRY TO SKIP A GATE.");
    bc_print_ln();
    bc_print_str_ln(" THE PLACE TO USE THESE OPTIONS IS WHEN THE COMPUTER ASKS:");
    bc_print_ln();
    bc_print_str_ln("OPTION?");
    bc_print_ln();
    bc_print_str_ln("                GOOD LUCK!");
    bc_print_ln();
    goto line_1470;

line_970:
    /* Line 970-980: Show elapsed time */
    bc_print_str("YOU'VE TAKEN");
    bc_print_num_semi(t + bc_rnd());
    bc_print_str_ln("SECONDS.");
    goto line_580;

line_1390:
    /* Line 1390-1410: Speed too low, retry */
    bc_print_str_ln("LET'S BE REALISTIC, OK?  LET'S GO BACK AND TRY AGAIN...");
    s = s1;
    goto line_555;

line_1420:
    /* Line 1420-1430: Invalid option */
    bc_print_str_ln("WHAT?");
    goto line_580;

line_1440:
    /* Line 1440-1460: Menu */
    bc_print_ln();
    bc_print_str("TYPE ");
    bc_print_str(bc_chr(34));
    bc_print_str("INS");
    bc_print_str(bc_chr(34));
    bc_print_str_ln(" FOR INSTRUCTIONS");
    bc_print_str("TYPE ");
    bc_print_str(bc_chr(34));
    bc_print_str("MAX");
    bc_print_str(bc_chr(34));
    bc_print_str_ln(" FOR APPROXIMATE MAXIMUM SPEEDS");
    bc_print_str("TYPE ");
    bc_print_str(bc_chr(34));
    bc_print_str("RUN");
    bc_print_str(bc_chr(34));
    bc_print_str_ln(" FOR THE BEGINNING OF THE RACE");

line_1470:
    /* Line 1470-1540: Command input */
    bc_print_str("COMMAND--");
    strcpy(a_str, bc_input_str_default());
    /* Line 1490: REM */
    if (strcmp(a_str, "INS") == 0) goto line_820;
    if (strcmp(a_str, "MAX") == 0) goto line_1550;
    if (strcmp(a_str, "RUN") == 0) goto line_410;
    bc_print_str(bc_chr(34));
    bc_print_str(a_str);
    bc_print_str(bc_chr(34));
    bc_print_str(" IS AN ILLEGAL COMMAND--RETRY");
    goto line_1470;

line_1550:
    /* Line 1550-1620: Show max speeds */
    bc_print_str_ln("GATE MAX");
    bc_print_str_ln(" #  M.P.H.");
    bc_print_str_ln("----------");
    bc_restore();
    for (int b = 1; b <= v; b++) {
        q = bc_read_num();
        bc_print_num_semi(b);
        bc_print_str("  ");
        bc_print_num_ln(q);
    }
    bc_restore();
    goto line_1470;

line_1630:
    /* Line 1630-1640: Over max speed penalty */
    t = t + 0.5;
    /* Continue to NEXT O - go back to loop */
    goto line_670_continue;

line_670_continue:
    /* Continue the loop from where we were after penalty */
    o++;
    if (o <= v) {
        q = bc_read_num();
        bc_print_ln();
        goto line_555;
    }
    /* Fall through to finish */
    bc_print_ln();
    bc_print_str("YOU TOOK");
    bc_print_num_semi(t + bc_rnd());
    bc_print_str_ln("SECONDS.");
    m = t;
    m = m / v;
    if (m < 1.5 - (a * 0.1)) goto line_1650;
    if (m < 2.9 - (a * 0.1)) goto line_1680;
    if (m < 4.4 - (a * 0.01)) goto line_1710;
    goto line_740;

line_1650:
    /* Line 1650-1670: Gold medal */
    bc_print_str_ln("YOU WON A GOLD MEDAL!");
    g[1] = g[1] + 1;
    goto line_1730;

line_1680:
    /* Line 1680-1700: Silver medal */
    bc_print_str_ln("YOU WON A SILVER MEDAL");
    s_arr[1] = s_arr[1] + 1;
    goto line_1730;

line_1710:
    /* Line 1710-1720: Bronze medal */
    bc_print_str_ln("YOU WON A BRONZE MEDAL");
    b_arr[1] = b_arr[1] + 1;

line_1730:
    goto line_740;

line_1740:
    /* Line 1740-1830: End game */
    bc_print_str_ln("THANKS FOR THE RACE");
    if (g[1] < 1) goto line_1770;
    bc_print_str("GOLD MEDALS:");
    bc_print_num_ln(g[1]);

line_1770:
    if (s_arr[1] < 1) goto line_1790;
    bc_print_str("SILVER MEDALS:");
    bc_print_num_ln(s_arr[1]);

line_1790:
    if (b_arr[1] < 1) goto line_1830;
    bc_print_str("BRONZE MEDALS:");
    bc_print_num_ln(b_arr[1]);

line_1830:
    basic_compat_cleanup();
    return 0;
}

/*
 * Subroutine at line 990: Handle speed option
 * Returns: 0 = continue normally
 *          1 = speed too low (goto 1390)
 *          2 = wiped out or caught (goto 740)
 */
static int sub_990(void) {
    int o1_int = (int)o1;

    switch (o1_int) {
        case 1:
            /* Line 1130-1140: Speed up a lot */
            s = s + bc_int(bc_rnd() * (10 - 5) + 5);
            goto line_1080;

        case 2:
            /* Line 1010-1050: Speed up a little */
            s = s + bc_int(bc_rnd() * (5 - 3) + 3);
            bc_print_num_semi(s);
            bc_print_str_ln("M.P.H.");
            if (s > q) goto line_1290;
            if (s > q - 1) {
                bc_print_str_ln("CLOSE ONE!");
            }
            return 0;

        case 3:
            /* Line 1170-1180: Speed up a teensy */
            s = s + bc_int(bc_rnd() * (4 - 1) + 1);
            goto line_1110;

        case 4:
            /* Line 1080-1090: Keep same speed */
line_1080:
            bc_print_num_semi(s);
            bc_print_str_ln("M.P.H.");
            goto line_1030;

        case 5:
            /* Line 1190-1200: Check a teensy */
            s = s - bc_int(bc_rnd() * (4 - 1) + 1);
            goto line_1110;

        case 6:
            /* Line 1100-1120: Check a little */
            s = s - bc_int(bc_rnd() * (5 - 3) + 3);
line_1110:
            bc_print_num_semi(s);
            bc_print_str_ln("M.P.H.");
            goto line_1030;

        case 7:
            /* Line 1150-1160: Check a lot */
            s = s - bc_int(bc_rnd() * (10 - 5) + 5);
            goto line_1110;

        case 8:
            /* Line 1210-1280: Cheat */
            bc_print_str_ln("***CHEAT");
            if (bc_rnd() < 0.7) {
                /* Line 1260-1280: Caught */
                bc_print_str_ln("AN OFFICIAL CAUGHT YOU!");
                bc_print_str("YOU TOOK");
                bc_print_num_semi(t + bc_rnd());
                bc_print_str_ln("SECONDS.");
                return 2;  /* goto 740 */
            }
            bc_print_str_ln("YOU MADE IT!");
            t = t + 1.5;
            return 0;

        default:
            return 0;
    }

line_1030:
    /* Line 1030-1070: Check if over max speed */
    if (s > q) goto line_1290;
    if (s > q - 1) {
        bc_print_str_ln("CLOSE ONE!");
    }
    return 0;

line_1290:
    /* Line 1290-1380: Went over max speed */
    if (bc_rnd() < ((s - q) * 0.1) + 0.2) {
        /* Line 1320-1380: Crashed */
        bc_print_str("YOU WENT OVER THE MAXIMUM SPEED AND ");
        if (bc_rnd() < 0.5) {
            bc_print_str_ln("WIPED OUT!");
        } else {
            bc_print_str_ln("SNAGGED A FLAG!");
        }
        bc_print_str("YOU TOOK");
        bc_print_num_semi(t + bc_rnd());
        bc_print_str_ln("SECONDS");
        return 2;  /* goto 740 */
    }
    bc_print_str_ln("YOU WENT OVER THE NAXIMUM SPEED AND MADE IT!");
    return 0;
}
