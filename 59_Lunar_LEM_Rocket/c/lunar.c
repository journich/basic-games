/*
 * Lunar - Lunar Landing Simulation - C Port
 * From "BASIC Computer Games" by David Ahl
 *
 * A simulation of an Apollo lunar landing capsule.
 * The player must manually control the retro rockets to land safely.
 *
 * C port using the Altair-C-Basic compatibility layer for
 * 100% output compatibility with the original BASIC version.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basic_compat.h"

/* Global variables matching BASIC program */
static double l;    /* Time in seconds */
static double a;    /* Altitude in miles */
static double v;    /* Velocity in miles/sec */
static double m;    /* Total mass */
static double n;    /* Dry mass (without fuel) */
static double g;    /* Gravity constant */
static double z;    /* Thrust efficiency */
static double k;    /* Burn rate */
static double t;    /* Time remaining in this interval */
static double s;    /* Time step */
static double w;    /* Final velocity in MPH */
static double d;    /* Temporary for calculations */
static double q;    /* Fuel ratio */
static double i_val; /* New altitude (I) */
static double j_val; /* New velocity (J) */

/* GOSUB 330 - Update variables after time step */
static void sub_330(void) {
    l = l + s;
    t = t - s;
    m = m - s * k;
    a = i_val;
    v = j_val;
}

/* GOSUB 420 - Calculate new altitude and velocity */
static void sub_420(void) {
    q = s * k / m;
    j_val = v + g * s + z * (-q - q * q / 2.0 - pow(q, 3) / 3.0 - pow(q, 4) / 4.0 - pow(q, 5) / 5.0);
    i_val = a - g * s * s / 2.0 - v * s + z * s * (q / 2.0 + q * q / 6.0 + pow(q, 3) / 12.0 + pow(q, 4) / 20.0 + pow(q, 5) / 30.0);
}

static void run_game(void) {
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 10-20: Title */
    bc_tab(33); bc_print_str_ln("LUNAR");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 30-60: Introduction */
    bc_print_str_ln("THIS IS A COMPUTER SIMULATION OF AN APOLLO LUNAR");
    bc_print_str_ln("LANDING CAPSULE.");
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("THE ON-BOARD COMPUTER HAS FAILED (IT WAS MADE BY");
    bc_print_str_ln("XEROX) SO YOU HAVE TO LAND THE CAPSULE MANUALLY.");

line_70:
    /* Line 70-110: Instructions */
    bc_print_ln();
    bc_print_str_ln("SET BURN RATE OF RETRO ROCKETS TO ANY VALUE BETWEEN");
    bc_print_str_ln("0 (FREE FALL) AND 200 (MAXIMUM BURN) POUNDS PER SECOND.");
    bc_print_str_ln("SET NEW BURN RATE EVERY 10 SECONDS.");
    bc_print_ln();
    bc_print_str_ln("CAPSULE WEIGHT 32,500 LBS; FUEL WEIGHT 16,000 LBS.");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("GOOD LUCK");

    /* Line 120: Initialize time */
    l = 0;

    /* Line 130: Print header */
    bc_print_ln();
    bc_print_str("SEC"); bc_print_str(",");
    bc_print_str("MI + FT"); bc_print_str(",");
    bc_print_str("MPH"); bc_print_str(",");
    bc_print_str("LB FUEL"); bc_print_str(",");
    bc_print_str_ln("BURN RATE");
    bc_print_ln();

    /* Line 140: Initialize physics variables */
    a = 120;        /* Altitude: 120 miles */
    v = 1;          /* Velocity: 1 mile/sec downward */
    m = 33000;      /* Total mass: 33000 lbs */
    n = 16500;      /* Dry mass: 16500 lbs */
    g = 0.001;      /* Gravity: 0.001 miles/sec^2 */
    z = 1.8;        /* Thrust factor */

line_150:
    /* Line 150: Print status and get input */
    bc_print_num_comma(l);
    bc_print_num_semi((double)bc_int(a));
    bc_print_num_comma((double)bc_int(5280.0 * (a - bc_int(a))));
    bc_print_num_comma(3600.0 * v);
    bc_print_num_comma(m - n);
    k = bc_input_num_default();
    t = 10;

line_160:
    /* Line 160: Check if out of fuel */
    if (m - n < 0.001) {
        goto line_240;
    }

line_170:
    /* Line 170: Check if time step complete */
    if (t < 0.001) {
        goto line_150;
    }

    /* Line 180-190: Calculate time step */
    s = t;
    if (m >= n + s * k) {
        goto line_200;
    }
    s = (m - n) / k;

line_200:
    /* Line 200: Calculate new position */
    sub_420();
    if (i_val <= 0) {
        goto line_340;
    }

    /* Line 210-220: Check velocity */
    if (v <= 0) {
        goto line_230;
    }
    if (j_val < 0) {
        goto line_370;
    }

line_230:
    /* Line 230: Update and loop */
    sub_330();
    goto line_160;

line_240:
    /* Line 240-260: Out of fuel */
    bc_print_str("FUEL OUT AT"); bc_print_num_semi(l); bc_print_str_ln("SECONDS");
    s = (-v + bc_sqr(v * v + 2.0 * a * g)) / g;
    v = v + g * s;
    l = l + s;
    w = 3600.0 * v;
    bc_print_str("ON MOON AT"); bc_print_num_semi(l);
    bc_print_str("SECONDS - IMPACT VELOCITY"); bc_print_num_semi(w);
    bc_print_str_ln("MPH");

    /* Line 274-320: Evaluate landing */
    if (w <= 1.2) {
        bc_print_str_ln("PERFECT LANDING!");
        goto line_440;
    }
    if (w <= 10) {
        bc_print_str_ln("GOOD LANDING (COULD BE BETTER)");
        goto line_440;
    }
    if (w > 60) {
        goto line_300;
    }
    bc_print_str_ln("CRAFT DAMAGE... YOU'RE STRANDED HERE UNTIL A RESCUE");
    bc_print_str_ln("PARTY ARRIVES. HOPE YOU HAVE ENOUGH OXYGEN!");
    goto line_440;

line_300:
    bc_print_str_ln("SORRY THERE WERE NO SURVIVORS. YOU BLEW IT!");
    bc_print_str("IN FACT, YOU BLASTED A NEW LUNAR CRATER");
    bc_print_num_semi(w * 0.227);
    bc_print_str_ln("FEET DEEP!");
    goto line_440;

line_340:
    /* Line 340-360: Approaching surface with fuel */
    if (s < 0.005) {
        goto line_260;
    }
    d = v + bc_sqr(v * v + 2.0 * a * (g - z * k / m));
    s = 2.0 * a / d;
    sub_420();
    sub_330();
    goto line_340;

line_260:
    /* Come here when fuel ran out during approach or very close */
    w = 3600.0 * v;
    bc_print_str("ON MOON AT"); bc_print_num_semi(l);
    bc_print_str("SECONDS - IMPACT VELOCITY"); bc_print_num_semi(w);
    bc_print_str_ln("MPH");

    if (w <= 1.2) {
        bc_print_str_ln("PERFECT LANDING!");
        goto line_440;
    }
    if (w <= 10) {
        bc_print_str_ln("GOOD LANDING (COULD BE BETTER)");
        goto line_440;
    }
    if (w > 60) {
        bc_print_str_ln("SORRY THERE WERE NO SURVIVORS. YOU BLEW IT!");
        bc_print_str("IN FACT, YOU BLASTED A NEW LUNAR CRATER");
        bc_print_num_semi(w * 0.227);
        bc_print_str_ln("FEET DEEP!");
        goto line_440;
    }
    bc_print_str_ln("CRAFT DAMAGE... YOU'RE STRANDED HERE UNTIL A RESCUE");
    bc_print_str_ln("PARTY ARRIVES. HOPE YOU HAVE ENOUGH OXYGEN!");
    goto line_440;

line_370:
    /* Line 370-410: Velocity reversal calculations */
    w = (1.0 - m * g / (z * k)) / 2.0;
    s = m * v / (z * k * (w + bc_sqr(w * w + v / z))) + 0.05;
    sub_420();

    if (i_val <= 0) {
        goto line_340;
    }
    sub_330();
    if (j_val > 0) {
        goto line_160;
    }
    if (v > 0) {
        goto line_370;
    }
    goto line_160;

line_440:
    /* Line 440: Ask to play again */
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("TRY AGAIN??");
    goto line_70;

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
