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

static double X;
static int I, J, K, U;

static void gosub_500(void) {
    X = bc_rnd();
}

static void run_game(void) {
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 5: Seed RND */
    bc_rnd_arg(-1);

    /* Lines 10-30: Title */
    bc_tab(30); bc_print_str_ln("POETRY");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    J = 0;
    K = 0;
    U = 0;

    goto line_215;

line_90:
    switch (I) {
        case 1: bc_print_str("MIDNIGHT DREARY"); goto line_210;
        case 2: bc_print_str("FIERY EYES"); goto line_210;
        case 3: bc_print_str("BIRD OR FIEND"); goto line_210;
        case 4: bc_print_str("THING OF EVIL"); goto line_210;
        case 5: bc_print_str("PROPHET"); goto line_210;
    }
    goto line_210;

line_110:
    switch (I) {
        case 1: bc_print_str("BEGUILING ME"); U = 2; goto line_210;
        case 2: bc_print_str("THRILLED ME"); goto line_210;
        case 3: bc_print_str("STILL SITTING...."); goto line_212;
        case 4: bc_print_str("NEVER FLITTING"); U = 2; goto line_210;
        case 5: bc_print_str("BURNED"); goto line_210;
    }
    goto line_210;

line_120:
    switch (I) {
        case 1: bc_print_str("AND MY SOUL"); goto line_210;
        case 2: bc_print_str("DARKNESS THERE"); goto line_210;
        case 3: bc_print_str("SHALL BE LIFTED"); goto line_210;
        case 4: bc_print_str("QUOTH THE RAVEN"); goto line_210;
        case 5:
            if (U == 0) goto line_210;
            bc_print_str("SIGN OF PARTING"); goto line_210;
    }
    goto line_210;

line_130:
    switch (I) {
        case 1: bc_print_str("NOTHING MORE"); goto line_210;
        case 2: bc_print_str("YET AGAIN"); goto line_210;
        case 3: bc_print_str("SLOWLY CREEPING"); goto line_210;
        case 4: bc_print_str("...EVERMORE"); goto line_210;
        case 5: bc_print_str("NEVERMORE"); goto line_210;
    }
    goto line_210;

line_210:
    gosub_500();
    if (U == 0 || X > 0.19) goto line_212;
    bc_print_str(",");
    U = 2;

line_212:
    gosub_500();
    if (X > 0.65) goto line_214;
    bc_print_str(" ");
    U = U + 1;
    goto line_215;

line_214:
    bc_print_ln();
    U = 0;

line_215:
    gosub_500();
    I = bc_int(bc_int(10 * X) / 2) + 1;

    J = J + 1;
    K = K + 1;

    if (U > 0 || bc_int(J / 2) != J / 2) goto line_240;
    bc_print_str("     ");

line_240:
    switch (J) {
        case 1: goto line_90;
        case 2: goto line_110;
        case 3: goto line_120;
        case 4: goto line_130;
    }

    /* Line 250 */
    J = 0;
    bc_print_ln();
    if (K > 20) goto line_270;
    goto line_215;

line_270:
    bc_print_ln();
    U = 0;
    K = 0;
    goto line_110;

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
