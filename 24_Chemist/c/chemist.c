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

static int T = 0;  /* Lives used */

static void run_game(void) {
    int A;
    double W, R, D;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 3-8: Title */
    bc_tab(33); bc_print_str_ln("CHEMIST");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 10-60: Instructions */
    bc_print_str_ln("THE FICTITIOUS CHEMICAL KRYPTOCYANIC ACID CAN ONLY BE");
    bc_print_str_ln("DILUTED BY THE RATIO OF 7 PARTS WATER TO 3 PARTS ACID.");
    bc_print_str_ln("IF ANY OTHER RATIO IS ATTEMPTED, THE ACID BECOMES UNSTABLE");
    bc_print_str_ln("AND SOON EXPLODES.  GIVEN THE AMOUNT OF ACID, YOU MUST");
    bc_print_str_ln("DECIDE WHO MUCH WATER TO ADD FOR DILUTION.  IF YOU MISS");
    bc_print_str_ln("YOU FACE THE CONSEQUENCES.");

line_100:
    /* Line 100: Generate acid amount */
    A = bc_int(bc_rnd() * 50);

    /* Line 110: Calculate correct water */
    W = 7.0 * A / 3.0;

    /* Lines 120-130: Get player input */
    bc_print_num_semi(A);
    bc_print_str("LITERS OF KRYPTOCYANIC ACID.  HOW MUCH WATER");
    R = bc_input_num_default();

    /* Lines 140-180: Check answer */
    D = bc_abs(W - R);
    if (D > W / 20) goto line_200;

    bc_print_str_ln(" GOOD JOB! YOU MAY BREATHE NOW, BUT DON'T INHALE THE FUMES!");
    bc_print_ln();
    goto line_100;

line_200:
    /* Lines 200-270: Explosion */
    bc_print_str_ln(" SIZZLE!  YOU HAVE JUST BEEN DESALINATED INTO A BLOB");
    bc_print_str_ln(" OF QUIVERING PROTOPLASM!");
    T = T + 1;

    if (T == 9) {
        bc_print_str_ln(" YOUR 9 LIVES ARE USED, BUT YOU WILL BE LONG REMEMBERED FOR");
        bc_print_str_ln(" YOUR CONTRIBUTIONS TO THE FIELD OF COMIC BOOK CHEMISTRY.");
        basic_compat_cleanup();
        return;
    }

    bc_print_str_ln(" HOWEVER, YOU MAY TRY AGAIN WITH ANOTHER LIFE.");
    goto line_100;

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
