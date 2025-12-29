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
    int N, I;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 1-3: Title */
    bc_tab(28); bc_print_str_ln("RUSSIAN ROULETTE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 5 */
    bc_print_str_ln("THIS IS A GAME OF >>>>>>>>>>RUSSIAN ROULETTE.");

line_10:
    bc_print_ln();
    bc_print_str_ln("HERE IS A REVOLVER.");

line_20:
    bc_print_str_ln("TYPE '1' TO SPIN CHAMBER AND PULL TRIGGER.");
    bc_print_str_ln("TYPE '2' TO GIVE UP.");
    bc_print_str("GO");

    /* Line 25 */
    N = 0;

line_30:
    I = (int)bc_input_num_default();

    /* Lines 31-33 */
    if (I == 2) {
        bc_print_str_ln("     CHICKEN!!!!!");
        goto line_72;
    }

    /* Line 35 */
    N = N + 1;

    /* Lines 40-60 */
    if (bc_rnd() > 0.833333) goto line_70;

    /* Line 45 */
    if (N > 10) goto line_80;

    /* Lines 50-60 */
    bc_print_str_ln("- CLICK -");
    bc_print_ln();
    goto line_30;

line_70:
    /* Lines 70-71: Dead */
    bc_print_str_ln("     BANG!!!!!   YOU'RE DEAD!");
    bc_print_str_ln("CONDOLENCES WILL BE SENT TO YOUR RELATIVES.");

line_72:
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 75 */
    bc_print_str_ln("...NEXT VICTIM...");
    goto line_20;

line_80:
    /* Lines 80-90: Winner */
    bc_print_str_ln("YOU WIN!!!!!");
    bc_print_str_ln("LET SOMEONE ELSE BLOW HIS BRAINS OUT.");
    goto line_10;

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
