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

static const char *A[40] = {
    "", /* 0 - unused */
    /* Group 1: 1-13 */
    "ABILITY", "BASAL", "BEHAVIORAL", "CHILD-CENTERED",
    "DIFFERENTIATED", "DISCOVERY", "FLEXIBLE", "HETEROGENEOUS",
    "HOMOGENEOUS", "MANIPULATIVE", "MODULAR", "TAVISTOCK",
    "INDIVIDUALIZED",
    /* Group 2: 14-26 */
    "LEARNING", "EVALUATIVE", "OBJECTIVE",
    "COGNITIVE", "ENRICHMENT", "SCHEDULING", "HUMANISTIC",
    "INTEGRATED", "NON-GRADED", "TRAINING", "VERTICAL AGE",
    "MOTIVATIONAL", "CREATIVE",
    /* Group 3: 27-39 */
    "GROUPING", "MODIFICATION",
    "ACCOUNTABILITY", "PROCESS", "CORE CURRICULUM", "ALGORITHM",
    "PERFORMANCE", "REINFORCEMENT", "OPEN CLASSROOM", "RESOURCE",
    "STRUCTURE", "FACILITY", "ENVIRONMENT"
};

static void run_game(void) {
    int i1, i2, i3;
    char y_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(26); bc_print_str_ln("BUZZWORD GENERATOR");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 40-80: Instructions */
    bc_print_str_ln("THIS PROGRAM PRINTS HIGHLY ACCEPTABLE PHRASES IN");
    bc_print_str_ln("'EDUCATOR-SPEAK' THAT YOU CAN WORK INTO REPORTS");
    bc_print_str_ln("AND SPEECHES.  WHENEVER A QUESTION MARK IS PRINTED,");
    bc_print_str_ln("TYPE A 'Y' FOR ANOTHER PHRASE OR 'N' TO QUIT.");
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("HERE'S THE FIRST PHRASE:");

line_110:
    /* Generate phrase from three groups */
    i1 = bc_int(13 * bc_rnd() + 1);
    i2 = bc_int(13 * bc_rnd() + 14);
    i3 = bc_int(13 * bc_rnd() + 27);

    bc_print_str(A[i1]);
    bc_print_str(" ");
    bc_print_str(A[i2]);
    bc_print_str(" ");
    bc_print_str_ln(A[i3]);
    bc_print_ln();

    strcpy(y_str, bc_input_str_default());
    if (strcmp(y_str, "Y") == 0) goto line_110;

    bc_print_str_ln("COME BACK WHEN YOU NEED HELP WITH ANOTHER REPORT!");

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
