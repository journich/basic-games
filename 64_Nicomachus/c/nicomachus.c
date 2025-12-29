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
    int A, B, C, D, I;
    char a_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-6: Title */
    bc_tab(33); bc_print_str_ln("NICOMA");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 10 */
    bc_print_str_ln("BOOMERANG PUZZLE FROM ARITHMETICA OF NICOMACHUS -- A.D. 90!");
    bc_print_ln();

line_30:
    /* Lines 30-65: Get remainders */
    bc_print_str_ln("PLEASE THINK OF A NUMBER BETWEEN 1 AND 100.");
    bc_print_str("YOUR NUMBER DIVIDED BY 3 HAS A REMAINDER OF");
    A = (int)bc_input_num_default();
    bc_print_str("YOUR NUMBER DIVIDED BY 5 HAS A REMAINDER OF");
    B = (int)bc_input_num_default();
    bc_print_str("YOUR NUMBER DIVIDED BY 7 HAS A REMAINDER OF");
    C = (int)bc_input_num_default();
    bc_print_ln();

    /* Lines 80-90: Thinking pause */
    bc_print_str_ln("LET ME THINK A MOMENT...");
    bc_print_ln();
    for (I = 1; I <= 1500; I++) {
        /* Pause loop */
    }

    /* Lines 100-130: Calculate number */
    D = 70 * A + 21 * B + 15 * C;
    while (D > 105) {
        D = D - 105;
    }

    /* Lines 140-160: Show result */
    bc_print_str("YOUR NUMBER WAS");
    bc_print_num_semi(D);
    bc_print_str(", RIGHT");
    strcpy(a_str, bc_input_str_default());
    bc_print_ln();

    /* Lines 170-250: Check response */
    if (strcmp(a_str, "YES") == 0) {
        bc_print_str_ln("HOW ABOUT THAT!!");
    } else if (strcmp(a_str, "NO") == 0) {
        bc_print_str_ln("I FEEL YOUR ARITHMETIC IS IN ERROR.");
    } else {
        bc_print_str("EH?  I DON'T UNDERSTAND '");
        bc_print_str(a_str);
        bc_print_str_ln("'  TRY 'YES' OR 'NO'.");
        bc_print_str("YOUR NUMBER WAS");
        bc_print_num_semi(D);
        bc_print_str(", RIGHT");
        strcpy(a_str, bc_input_str_default());
        bc_print_ln();
        if (strcmp(a_str, "YES") == 0) {
            bc_print_str_ln("HOW ABOUT THAT!!");
        } else {
            bc_print_str_ln("I FEEL YOUR ARITHMETIC IS IN ERROR.");
        }
    }

    /* Lines 250-270 */
    bc_print_ln();
    bc_print_str_ln("LET'S TRY ANOTHER.");
    goto line_30;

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
