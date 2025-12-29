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
#include <math.h>
#include "basic_compat.h"

static void run_game(void) {
    double t_array[21];     /* T(20) - Time for each bounce */
    double s2;              /* Time increment */
    double v;               /* Initial velocity */
    double c;               /* Coefficient of elasticity */
    int s1;                 /* Number of bounces to simulate */
    int i;
    double h;               /* Height */
    double l;               /* Accumulated time */
    double t;               /* Current time in bounce */
    double height_calc;     /* Calculated height at time t */

    /* Initialize compatibility layer */
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(33);
    bc_print_str_ln("BOUNCE");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 100-134: Instructions */
    bc_print_str_ln("THIS SIMULATION LETS YOU SPECIFY THE INITIAL VELOCITY");
    bc_print_str_ln("OF A BALL THROWN STRAIGHT UP, AND THE COEFFICIENT OF");
    bc_print_str_ln("ELASTICITY OF THE BALL.  PLEASE USE A DECIMAL FRACTION");
    bc_print_str_ln("COEFFICIENCY (LESS THAN 1).");
    bc_print_ln();
    bc_print_str_ln("YOU ALSO SPECIFY THE TIME INCREMENT TO BE USED IN");
    bc_print_str_ln("'STROBING' THE BALL'S FLIGHT (TRY .1 INITIALLY).");
    bc_print_ln();

line_135:
    /* Line 135: INPUT "TIME INCREMENT (SEC)";S2 */
    s2 = bc_input_num("TIME INCREMENT (SEC)");

    /* Line 140 */
    bc_print_ln();

    /* Line 150: INPUT "VELOCITY (FPS)";V */
    v = bc_input_num("VELOCITY (FPS)");

    /* Line 160 */
    bc_print_ln();

    /* Line 170: INPUT "COEFFICIENT";C */
    c = bc_input_num("COEFFICIENT");

    /* Line 180 */
    bc_print_ln();

    /* Lines 182-184 */
    bc_print_str_ln("FEET");
    bc_print_ln();

    /* Line 186: S1=INT(70/(V/(16*S2))) */
    s1 = bc_int(70 / (v / (16 * s2)));

    /* Lines 190-210: Calculate time for each bounce */
    for (i = 1; i <= s1; i++) {
        /* Line 200: T(I)=V*C^(I-1)/16 */
        t_array[i] = v * pow(c, i - 1) / 16;
    }

    /* Lines 220-300: Main display loop */
    /* Line 220: FOR H=INT(-16*(V/32)^2+V^2/32+.5) TO 0 STEP -.5 */
    for (h = bc_int(-16 * pow(v / 32, 2) + v * v / 32 + 0.5); h >= 0; h -= 0.5) {
        /* Line 221: IF INT(H)<>H THEN 225 */
        if (bc_int(h) != h) goto line_225;

        /* Line 222: PRINT H; */
        bc_print_num_semi(h);

line_225:
        /* Line 225: L=0 */
        l = 0;

        /* Line 230: FOR I=1 TO S1 */
        for (i = 1; i <= s1; i++) {
            /* Line 240: FOR T=0 TO T(I) STEP S2 */
            for (t = 0; t <= t_array[i]; t += s2) {
                /* Line 245: L=L+S2 */
                l = l + s2;

                /* Line 250: IF ABS(H-(.5*(-32)*T^2+V*C^(I-1)*T))>.25 THEN 270 */
                height_calc = 0.5 * (-32) * t * t + v * pow(c, i - 1) * t;
                if (bc_abs(h - height_calc) > 0.25) goto line_270;

                /* Line 260: PRINT TAB(L/S2);"0"; */
                bc_tab((int)(l / s2));
                bc_print_str("0");

line_270:
                ; /* NEXT T continues */
            }

            /* Line 275: T=T(I+1)/2 */
            t = t_array[i + 1] / 2;

            /* Line 276: IF -16*T^2+V*C^(I-1)*T<H THEN 290 */
            if (-16 * t * t + v * pow(c, i - 1) * t < h) goto line_290;

            /* Line 280: NEXT I */
        }

line_290:
        /* Line 290: PRINT */
        bc_print_ln();

        /* Line 300: NEXT H */
    }

    /* Lines 310-340: Print bottom axis dots */
    /* Line 310: PRINT TAB(1); */
    bc_tab(1);

    /* Line 320: FOR I=1 TO INT(L+1)/S2+1 */
    for (i = 1; i <= bc_int(l + 1) / s2 + 1; i++) {
        /* Line 330: PRINT "."; */
        bc_print_str(".");
    }

    /* Line 350 */
    bc_print_ln();

    /* Lines 355-390: Print time labels */
    /* Line 355: PRINT " 0"; */
    bc_print_str(" 0");

    /* Line 360: FOR I=1 TO INT(L+.9995) */
    for (i = 1; i <= bc_int(l + 0.9995); i++) {
        /* Line 380: PRINT TAB(INT(I/S2));I; */
        bc_tab(bc_int(i / s2));
        bc_print_num_semi(i);
    }

    /* Line 400 */
    bc_print_ln();

    /* Line 410: PRINT TAB(INT(L+1)/(2*S2)-2);"SECONDS" */
    bc_tab(bc_int(l + 1) / (2 * s2) - 2);
    bc_print_str_ln("SECONDS");

    /* Line 420 */
    bc_print_ln();

    /* Line 430: GOTO 135 */
    goto line_135;

    /* Line 440: END - unreachable due to loop */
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
