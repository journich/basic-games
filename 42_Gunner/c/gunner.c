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

static void run_game(void) {
    int R, T, S, S1, Z, E, X;
    double B, B2, I_val;
    char z_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(30); bc_print_str_ln("GUNNER");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 130-160: Instructions */
    bc_print_str_ln("YOU ARE THE OFFICER-IN-CHARGE, GIVING ORDERS TO A GUN");
    bc_print_str_ln("CREW, TELLING THEM THE DEGREES OF ELEVATION YOU ESTIMATE");
    bc_print_str_ln("WILL PLACE A PROJECTILE ON TARGET.  A HIT WITHIN 100 YARDS");
    bc_print_str_ln("OF THE TARGET WILL DESTROY IT.");
    bc_print_ln();

line_170:
    /* Line 170: Generate gun range */
    R = bc_int(40000 * bc_rnd() + 20000);
    bc_print_str("MAXIMUM RANGE OF YOUR GUN IS");
    bc_print_num_semi(R);
    bc_print_str_ln(" YARDS.");
    Z = 0;
    bc_print_ln();
    S1 = 0;

line_200:
    /* Line 200: Generate target distance */
    T = bc_int(R * (0.1 + 0.8 * bc_rnd()));
    S = 0;

line_370:
    bc_print_str("DISTANCE TO THE TARGET IS ");
    bc_print_num_semi(T);
    bc_print_str_ln(" YARDS.");
    bc_print_ln();

line_390:
    bc_print_ln();
    B = bc_input_num("ELEVATION");

    /* Lines 420-430: Validate elevation */
    if (B > 89) {
        bc_print_str_ln("MAXIMUM ELEVATION IS 89 DEGREES.");
        goto line_390;
    }
    if (B < 1) {
        bc_print_str_ln("MINIMUM ELEVATION IS ONE DEGREE.");
        goto line_390;
    }

    /* Line 440-446: Count shots */
    S = S + 1;
    if (S >= 6) {
        bc_print_ln();
        bc_print_str("BOOM !!!!   YOU HAVE JUST BEEN DESTROYED ");
        bc_print_str_ln("BY THE ENEMY.");
        bc_print_ln();
        bc_print_ln();
        bc_print_ln();
        goto line_495;
    }

    /* Line 450: Calculate projectile distance */
    B2 = 2 * B / 57.3;
    I_val = R * bc_sin(B2);
    X = T - (int)I_val;
    E = bc_int(X);

    /* Lines 460-480: Check hit */
    if (bc_abs(E) < 100) {
        bc_print_str("*** TARGET DESTROYED ***  ");
        bc_print_num_semi(S);
        bc_print_str_ln("ROUNDS OF AMMUNITION EXPENDED.");
        S1 = S1 + S;
        if (Z == 4) goto line_490;
        Z = Z + 1;
        bc_print_ln();
        bc_print_str_ln("THE FORWARD OBSERVER HAS SIGHTED MORE ENEMY ACTIVITY...");
        goto line_200;
    }

    if (E > 100) {
        bc_print_str("SHORT OF TARGET BY ");
        bc_print_num_semi(bc_abs(E));
        bc_print_str_ln("YARDS.");
    } else {
        bc_print_str("OVER TARGET BY ");
        bc_print_num_semi(bc_abs(E));
        bc_print_str_ln("YARDS.");
    }
    goto line_390;

line_490:
    bc_print_ln();
    bc_print_ln();
    bc_print_str("TOTAL ROUNDS EXPENDED WERE:");
    bc_print_num_ln(S1);
    if (S1 > 18) goto line_495;
    bc_print_str_ln("NICE SHOOTING !!");
    goto line_500;

line_495:
    bc_print_str_ln("BETTER GO BACK TO FORT SILL FOR REFRESHER TRAINING!");

line_500:
    bc_print_ln();
    strcpy(z_str, bc_input_str("TRY AGAIN (Y OR N)"));
    if (strcmp(z_str, "Y") == 0) goto line_170;

    bc_print_ln();
    bc_print_str_ln("OK.  RETURN TO BASE CAMP.");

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
