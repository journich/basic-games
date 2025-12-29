/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2025 Tim Buchalka
 *
 * C port of a game from "BASIC Computer Games" edited by David H. Ahl (1978).
 * The original BASIC programs are Copyright (c) 1978 David H. Ahl.
 * https://en.wikipedia.org/wiki/BASIC_Computer_Games
 */


#include <string.h>
#include "basic_compat.h"

/* Global variables matching BASIC */
static double r;      /* Shot counter */
static double r1;     /* Radians to degrees conversion: 57.296 */
static double p;      /* PI */
static double a, b;   /* Radian angles from X and Z axes */
static double q, w;   /* Angle degrees */
static double p1;     /* Distance to target */
static double x, y, z;        /* Target coordinates */
static double a1, b1, p2;     /* User input: angle from X, angle from Z, distance */
static double x1, y1, z1;     /* Shot coordinates */
static double d;      /* Distance from explosion to target */
static double x2, y2, z2;     /* Offsets */
static double p3;     /* Estimated distance */

/* RND test mode */
static void rnd_test(void) {
    basic_compat_init(72);
    for (int i = 0; i < 100; i++) {
        bc_print_num_ln(bc_rnd());
    }
    basic_compat_cleanup();
}

int main(int argc, char *argv[]) {
    /* Check for --rnd-test mode */
    if (argc > 1 && strcmp(argv[1], "--rnd-test") == 0) {
        rnd_test();
        return 0;
    }

    basic_compat_init(72);

    /* 10-30: Title */
    bc_tab(33); bc_print_str_ln("TARGET");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* 100: Initialize constants */
    r = 1;
    r1 = 57.296;
    p = 3.14159;

    /* 110-190: Instructions */
    bc_print_str_ln("YOU ARE THE WEAPONS OFFICER ON THE STARSHIP ENTERPRISE");
    bc_print_str_ln("AND THIS IS A TEST TO SEE HOW ACCURATE A SHOT YOU");
    bc_print_str_ln("ARE IN A THREE-DIMENSIONAL RANGE.  YOU WILL BE TOLD");
    bc_print_str_ln("THE RADIAN OFFSET FOR THE X AND Z AXES, THE LOCATION");
    bc_print_str_ln("OF THE TARGET IN THREE DIMENSIONAL RECTANGULAR COORDINATES,");
    bc_print_str_ln("THE APPROXIMATE NUMBER OF DEGREES FROM THE X AND Z");
    bc_print_str_ln("AXES, AND THE APPROXIMATE DISTANCE TO THE TARGET.");
    bc_print_str_ln("YOU WILL THEN PROCEEED TO SHOOT AT THE TARGET UNTIL IT IS");
    bc_print_str_ln("DESTROYED!");
    bc_print_ln();
    bc_print_str_ln("GOOD LUCK!!");
    bc_print_ln();
    bc_print_ln();

line_220:
    /* 220: Generate new target */
    a = bc_rnd() * 2 * p;
    b = bc_rnd() * 2 * p;
    q = bc_int(a * r1);
    w = bc_int(b * r1);

    /* 260: Print radians */
    bc_print_str("RADIANS FROM X AXIS =");
    bc_print_num_semi(a);
    bc_print_str("   FROM Z AXIS =");
    bc_print_num_ln(b);

    /* 280-290: Calculate target position */
    p1 = 100000 * bc_rnd() + bc_rnd();
    x = bc_sin(b) * bc_cos(a) * p1;
    y = bc_sin(b) * bc_sin(a) * p1;
    z = bc_cos(b) * p1;

    /* 340: Print target coordinates */
    bc_print_str("TARGET SIGHTED: APPROXIMATE COORDINATES:  X=");
    bc_print_num_semi(x);
    bc_print_str("  Y=");
    bc_print_num_semi(y);
    bc_print_str("  Z=");
    bc_print_num_ln(z);

line_345:
    /* 345: Increment shot counter */
    r = r + 1;
    if (r > 5) goto line_390;

    /* 350: ON R GOTO */
    if (r == 1) goto line_355;
    if (r == 2) goto line_360;
    if (r == 3) goto line_365;
    if (r == 4) goto line_370;
    if (r == 5) goto line_375;
    goto line_390;

line_355:
    p3 = bc_int(p1 * 0.05) * 20;
    goto line_390;

line_360:
    p3 = bc_int(p1 * 0.1) * 10;
    goto line_390;

line_365:
    p3 = bc_int(p1 * 0.5) * 2;
    goto line_390;

line_370:
    p3 = bc_int(p1);
    goto line_390;

line_375:
    p3 = p1;

line_390:
    /* 390: Print estimated distance */
    bc_print_str("     ESTIMATED DISTANCE:");
    bc_print_num_ln(p3);

    /* 400-405: Get input */
    bc_print_ln();
    bc_print_str("INPUT ANGLE DEVIATION FROM X, DEVIATION FROM Z, DISTANCE");
    a1 = bc_input_num_default();
    b1 = bc_input_num_default();
    p2 = bc_input_num_default();

    /* 410: Check if blew self up */
    bc_print_ln();
    if (p2 < 20) {
        bc_print_str_ln("YOU BLEW YOURSELF UP!!");
        goto line_580;
    }

    /* 420-425: Convert to radians and print */
    a1 = a1 / r1;
    b1 = b1 / r1;
    bc_print_str("RADIANS FROM X AXIS =");
    bc_print_num_semi(a1);
    bc_print_str("  ");
    bc_print_str("FROM Z AXIS =");
    bc_print_num_ln(b1);

    /* 480: Calculate shot position */
    x1 = p2 * bc_sin(b1) * bc_cos(a1);
    y1 = p2 * bc_sin(b1) * bc_sin(a1);
    z1 = p2 * bc_cos(b1);

    /* 510: Calculate distance */
    d = bc_sqr((x1 - x) * (x1 - x) + (y1 - y) * (y1 - y) + (z1 - z) * (z1 - z));

    /* 520: Check if hit */
    if (d > 20) goto line_670;

    /* 530-570: Hit! */
    bc_print_ln();
    bc_print_str_ln(" * * * HIT * * *   TARGET IS NON-FUNCTIONAL");
    bc_print_ln();
    bc_print_str("DISTANCE OF EXPLOSION FROM TARGET WAS");
    bc_print_num_semi(d);
    bc_print_str_ln("KILOMETERS.");
    bc_print_ln();
    bc_print_str("MISSION ACCOMPLISHED IN ");
    bc_print_num_semi(r);
    bc_print_str_ln(" SHOTS.");

line_580:
    /* 580: Reset and next target */
    r = 0;
    for (int i = 1; i <= 5; i++) {
        bc_print_ln();
    }
    bc_print_str_ln("NEXT TARGET...");
    bc_print_ln();

    /* 590: Go to next target */
    goto line_220;

line_670:
    /* 670-820: Missed - show where shot went */
    x2 = x1 - x;
    y2 = y1 - y;
    z2 = z1 - z;

    if (x2 < 0) goto line_730;

    /* 710 */
    bc_print_str("SHOT IN FRONT OF TARGET");
    bc_print_num_semi(x2);
    bc_print_str_ln("KILOMETERS.");
    goto line_740;

line_730:
    bc_print_str("SHOT BEHIND TARGET");
    bc_print_num_semi(-x2);
    bc_print_str_ln("KILOMETERS.");

line_740:
    if (y2 < 0) goto line_770;

    /* 750 */
    bc_print_str("SHOT TO LEFT OF TARGET");
    bc_print_num_semi(y2);
    bc_print_str_ln("KILOMETERS.");
    goto line_780;

line_770:
    bc_print_str("SHOT TO RIGHT OF TARGET");
    bc_print_num_semi(-y2);
    bc_print_str_ln("KILOMETERS.");

line_780:
    if (z2 < 0) goto line_810;

    /* 790 */
    bc_print_str("SHOT ABOVE TARGET");
    bc_print_num_semi(z2);
    bc_print_str_ln("KILOMETERS.");
    goto line_820;

line_810:
    bc_print_str("SHOT BELOW TARGET");
    bc_print_num_semi(-z2);
    bc_print_str_ln("KILOMETERS.");

line_820:
    bc_print_str("APPROX POSITION OF EXPLOSION:  X=");
    bc_print_num_semi(x1);
    bc_print_str("   Y=");
    bc_print_num_semi(y1);
    bc_print_str("   Z=");
    bc_print_num_ln(z1);
    bc_print_str("     DISTANCE FROM TARGET =");
    bc_print_num_ln(d);
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    goto line_345;

    basic_compat_cleanup();
    return 0;
}
