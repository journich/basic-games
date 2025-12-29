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
#include <stdbool.h>
#include "basic_compat.h"

static void run_game(void) {
    int a;              /* Side selection */
    int b;              /* Italy target */
    int g;              /* Allied aircraft */
    int m;              /* Germany target */
    int d;              /* Number of missions flown */
    int r;              /* Enemy weapons */
    int s;              /* Enemy gunner hit rate */
    int t;              /* Missile adjustment */
    char f_str[256];    /* First kamikaze mission response */
    char u_str[256];    /* Another mission response */

    /* Initialize compatibility layer */
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

line_8:
    /* Line 8: PRINT "YOU ARE A PILOT IN A WORLD WAR II BOMBER." */
    bc_print_str_ln("YOU ARE A PILOT IN A WORLD WAR II BOMBER.");

line_10:
    /* Line 10: INPUT "WHAT SIDE -- ITALY(1), ALLIES(2), JAPAN(3), GERMANY(4)";A */
    a = (int)bc_input_num("WHAT SIDE -- ITALY(1), ALLIES(2), JAPAN(3), GERMANY(4)");

    /* Line 20: IF A>0 AND A<5 THEN 25 */
    if (a > 0 && a < 5) goto line_25;

    /* Line 22: PRINT "TRY AGAIN..." : GOTO 10 */
    bc_print_str_ln("TRY AGAIN...");
    goto line_10;

line_25:
    /* Line 25: ON A GOTO 30, 110, 200, 220 */
    if (a == 1) goto line_30;
    if (a == 2) goto line_110;
    if (a == 3) goto line_200;
    if (a == 4) goto line_220;
    goto line_10;  /* Safety fallback */

line_30:
    /* Italy - Line 30 */
    b = (int)bc_input_num("YOUR TARGET -- ALBANIA(1), GREECE(2), NORTH AFRICA(3)");

    /* Line 40: IF B>0 AND B<4 THEN 45 */
    if (b > 0 && b < 4) goto line_45;

    /* Line 42 */
    bc_print_str_ln("TRY AGAIN...");
    goto line_30;

line_45:
    bc_print_ln();
    if (b == 1) goto line_50;
    if (b == 2) goto line_80;
    if (b == 3) goto line_90;
    goto line_30;

line_50:
    bc_print_str_ln("SHOULD BE EASY -- YOU'RE FLYING A NAZI-MADE PLANE.");
    goto line_280;

line_80:
    bc_print_str_ln("BE CAREFUL!!!");
    goto line_280;

line_90:
    bc_print_str_ln("YOU'RE GOING FOR THE OIL, EH?");
    goto line_280;

line_110:
    /* Allies - Line 110 */
    g = (int)bc_input_num("AIRCRAFT -- LIBERATOR(1), B-29(2), B-17(3), LANCASTER(4)");

    /* Line 120 */
    if (g > 0 && g < 5) goto line_125;

    /* Line 122 */
    bc_print_str_ln("TRY AGAIN...");
    goto line_110;

line_125:
    bc_print_ln();
    if (g == 1) goto line_130;
    if (g == 2) goto line_150;
    if (g == 3) goto line_170;
    if (g == 4) goto line_190;
    goto line_110;

line_130:
    bc_print_str_ln("YOU'VE GOT 2 TONS OF BOMBS FLYING FOR PLOESTI.");
    goto line_280;

line_150:
    bc_print_str_ln("YOU'RE DUMPING THE A-BOMB ON HIROSHIMA.");
    goto line_280;

line_170:
    bc_print_str_ln("YOU'RE CHASING THE BISMARK IN THE NORTH SEA.");
    goto line_280;

line_190:
    bc_print_str_ln("YOU'RE BUSTING A GERMAN HEAVY WATER PLANT IN THE RUHR.");
    goto line_280;

line_200:
    /* Japan - Kamikaze mission */
    bc_print_str_ln("YOU'RE FLYING A KAMIKAZE MISSION OVER THE USS LEXINGTON.");
    strcpy(f_str, bc_input_str("YOUR FIRST KAMIKAZE MISSION(Y OR N)"));

    /* Line 207: IF F$="N" THEN S=0 : GOTO 358 */
    if (strcmp(f_str, "N") == 0) {
        s = 0;
        goto line_358;
    }

    /* Line 210 */
    bc_print_ln();
    if (bc_rnd() > 0.65) goto line_325;
    goto line_380;

line_220:
    /* Germany */
    bc_print_str_ln("A NAZI, EH?  OH WELL.  ARE YOU GOING FOR RUSSIA(1),");
    m = (int)bc_input_num("ENGLAND(2), OR FRANCE(3)");
    if (m > 0 && m < 4) goto line_235;

    /* Line 232 */
    bc_print_str_ln("TRY AGAIN...");
    goto line_220;

line_235:
    bc_print_ln();
    if (m == 1) goto line_250;
    if (m == 2) goto line_260;
    if (m == 3) goto line_270;
    goto line_220;

line_250:
    bc_print_str_ln("YOU'RE NEARING STALINGRAD.");
    goto line_280;

line_260:
    bc_print_str_ln("NEARING LONDON.  BE CAREFUL, THEY'VE GOT RADAR.");
    goto line_280;

line_270:
    bc_print_str_ln("NEARING VERSAILLES.  DUCK SOUP.  THEY'RE NEARLY DEFENSELESS.");
    /* Fall through to line_280 */

line_280:
    bc_print_ln();

line_285:
    d = (int)bc_input_num("HOW MANY MISSIONS HAVE YOU FLOWN");

    /* Line 290: IF D<160 THEN 300 */
    if (d < 160) goto line_300;

    /* Lines 292-297 */
    bc_print_str_ln("MISSIONS, NOT MILES...");
    bc_print_str_ln("150 MISSIONS IS HIGH EVEN FOR OLD-TIMERS.");
    bc_print_str("NOW THEN, ");
    goto line_285;

line_300:
    bc_print_ln();
    if (d < 100) goto line_310;

    /* Line 305 */
    bc_print_str_ln("THAT'S PUSHING THE ODDS!");
    goto line_320;

line_310:
    if (d < 25) {
        bc_print_str_ln("FRESH OUT OF TRAINING, EH?");
    }

line_320:
    bc_print_ln();
    /* Line 320: IF D<160*RND(1) THEN 330 */
    if (d < 160 * bc_rnd()) goto line_330;

line_325:
    /* Line 325: PRINT "DIRECT HIT!!!! "INT(100*RND(1))"KILLED." */
    bc_print_str("DIRECT HIT!!!! ");
    bc_print_num_semi(bc_int(100 * bc_rnd()));
    bc_print_str_ln(" KILLED.");

    /* Line 327 */
    bc_print_str_ln("MISSION SUCCESSFUL.");
    goto line_390;

line_330:
    /* Line 330: PRINT "MISSED TARGET BY"INT(2+30*RND(1))"MILES!" */
    bc_print_str("MISSED TARGET BY");
    bc_print_num_semi(bc_int(2 + 30 * bc_rnd()));
    bc_print_str_ln(" MILES!");

    /* Line 335 */
    bc_print_str_ln("NOW YOU'RE REALLY IN FOR IT !!");
    bc_print_ln();

line_340:
    r = (int)bc_input_num("DOES THE ENEMY HAVE GUNS(1), MISSILES(2), OR BOTH(3)");

    /* Line 345 */
    if (r > 0 && r < 4) goto line_350;

    /* Line 347 */
    bc_print_str_ln("TRY AGAIN...");
    goto line_340;

line_350:
    bc_print_ln();
    t = 0;
    if (r == 2) goto line_360;

    /* Line 355 */
    s = (int)bc_input_num("WHAT'S THE PERCENT HIT RATE OF ENEMY GUNNERS (10 TO 50)");

    /* Line 357: IF S<10 THEN PRINT "YOU LIE, BUT YOU'LL PAY...": GOTO 380 */
    if (s < 10) {
        bc_print_str_ln("YOU LIE, BUT YOU'LL PAY...");
        goto line_380;
    }

line_358:
    bc_print_ln();

line_360:
    bc_print_ln();
    if (r > 1) t = 35;

    /* Line 365: IF S+T>100*RND(1) THEN 380 */
    if (s + t > 100 * bc_rnd()) goto line_380;

    /* Line 370 */
    bc_print_str_ln("YOU MADE IT THROUGH TREMENDOUS FLAK!!");
    goto line_390;

line_380:
    bc_print_str_ln("* * * * BOOM * * * *");
    bc_print_str_ln("YOU HAVE BEEN SHOT DOWN.....");
    bc_print_str_ln("DEARLY BELOVED, WE ARE GATHERED HERE TODAY TO PAY OUR");
    bc_print_str_ln("LAST TRIBUTE...");

line_390:
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    strcpy(u_str, bc_input_str("ANOTHER MISSION (Y OR N)"));

    /* Line 395 */
    if (strcmp(u_str, "Y") == 0) goto line_8;

    /* Line 400 */
    bc_print_str_ln("CHICKEN !!!");
    bc_print_ln();

    basic_compat_cleanup();
}

/*
 * RND test mode - outputs N random numbers for comparison testing.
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
