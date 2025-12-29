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
#include <math.h>
#include "basic_compat.h"

/* Maximum 100 piles, 11 bits for binary representation */
static double a[101];       /* Pile sizes (1-indexed) */
static double b[101][11];   /* Binary representation b[pile][bit] */
static int d[3];            /* Non-empty pile indices for endgame (1-indexed) */
static int w;               /* Win option: 1=take last wins, 2=avoid last wins */
static int n;               /* Number of piles */

/* Check if all piles are empty */
static int check_all_empty(void) {
    /* Lines 1570-1630 */
    for (int i = 1; i <= n; i++) {
        if (a[i] != 0) {
            return 0;  /* Not empty */
        }
    }
    return 1;  /* All empty */
}

static void print_piles(void) {
    /* Lines 1380-1410 */
    bc_print_str_ln("PILE  SIZE");
    for (int i = 1; i <= n; i++) {
        bc_print_num_semi(i);
        bc_print_num_ln(a[i]);
    }
}

static void print_instructions(void) {
    /* Lines 310-430 */
    bc_print_str_ln("THE GAME IS PLAYED WITH A NUMBER OF PILES OF OBJECTS.");
    bc_print_str_ln("ANY NUMBER OF OBJECTS ARE REMOVED FROM ONE PILE BY YOU AND");
    bc_print_str_ln("THE MACHINE ALTERNATELY.  ON YOUR TURN, YOU MAY TAKE");
    bc_print_str_ln("ALL THE OBJECTS THAT REMAIN IN ANY PILE, BUT YOU MUST");
    bc_print_str_ln("TAKE AT LEAST ONE OBJECT, AND YOU MAY TAKE OBJECTS FROM");
    bc_print_str_ln("ONLY ONE PILE ON A SINGLE TURN.  YOU MUST SPECIFY WHETHER");
    bc_print_str_ln("WINNING IS DEFINED AS TAKING OR NOT TAKING THE LAST OBJECT,");
    bc_print_str_ln("THE NUMBER OF PILES IN THE GAME, AND HOW MANY OBJECTS ARE");
    bc_print_str_ln("ORIGINALLY IN EACH PILE.  EACH PILE MAY CONTAIN A");
    bc_print_str_ln("DIFFERENT NUMBER OF OBJECTS.");
    bc_print_str_ln("THE MACHINE WILL SHOW ITS MOVE BY LISTING EACH PILE AND THE");
    bc_print_str_ln("NUMBER OF OBJECTS REMAINING IN THE PILES AFTER  EACH OF ITS");
    bc_print_str_ln("MOVES.");
}

static void run_game(void) {
    const char *z_str;
    const char *q9_str;
    double x_val, y_val;
    int x, y;
    int c, g;
    double h, e, f;
    int z;
    int i, j;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 100-120: Title */
    bc_tab(33);
    bc_print_str_ln("NIM");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 220 */
    bc_print_str_ln("THIS IS THE GAME OF NIM.");

    /* Lines 230-300: Instructions prompt */
    bc_print_str("DO YOU WANT INSTRUCTIONS");

line_240:
    z_str = bc_input_str_default();
    if (strcmp(z_str, "NO") == 0 || strcmp(z_str, "no") == 0) {
        goto line_440;
    }
    if (strcmp(z_str, "YES") == 0 || strcmp(z_str, "yes") == 0) {
        print_instructions();
        goto line_440;
    }
    bc_print_str_ln("PLEASE ANSWER YES OR NO");
    goto line_240;

line_440:
    bc_print_ln();

    /* Lines 450-480: Get win option */
line_450:
    bc_print_str("ENTER WIN OPTION - 1 TO TAKE LAST, 2 TO AVOID LAST");
    w = (int)bc_input_num_default();
    if (w != 1 && w != 2) goto line_450;

    /* Lines 490-610: Get pile configuration */
line_490:
    bc_print_str("ENTER NUMBER OF PILES");
    n = (int)bc_input_num_default();
    if (n > 100 || n < 1 || n != (int)n) goto line_490;

    bc_print_str_ln("ENTER PILE SIZES");
    for (i = 1; i <= n; i++) {
line_560:
        bc_print_num_semi(i);
        a[i] = bc_input_num_default();
        if (a[i] > 2000 || a[i] < 1 || a[i] != bc_int(a[i])) goto line_560;
    }

    /* Lines 620-690: Who moves first? */
    bc_print_str("DO YOU WANT TO MOVE FIRST");
line_630:
    q9_str = bc_input_str_default();
    if (strcmp(q9_str, "YES") == 0 || strcmp(q9_str, "yes") == 0) {
        goto line_1450;
    }
    if (strcmp(q9_str, "NO") == 0 || strcmp(q9_str, "no") == 0) {
        goto line_700;
    }
    bc_print_str_ln("PLEASE ANSWER YES OR NO.");
    goto line_630;

line_700:
    /* Lines 700-930: Check for endgame when W=2 (avoid last) */
    if (w == 1) goto line_940;

    /* Count non-empty piles */
    c = 0;
    for (i = 1; i <= n; i++) {
        if (a[i] == 0) continue;
        c = c + 1;
        if (c == 3) goto line_840;
        d[c] = i;
    }

    if (c == 2) goto line_920;
    /* c == 1 */
    if (a[d[1]] > 1) goto line_820;
    /* Line 800 */
    bc_print_str_ln("MACHINE LOSES");
    goto line_1640;

line_820:
    bc_print_str_ln("MACHINE WINS");
    goto line_1640;

line_840:
    /* 3+ non-empty piles: check if all have size 1 */
    c = 0;
    for (i = 1; i <= n; i++) {
        if (a[i] > 1) goto line_940;  /* Not all size 1 */
        if (a[i] == 0) continue;
        c = c + 1;
    }
    /* All non-empty piles have size 1 */
    if ((c % 2) != 0) goto line_800;  /* Odd number of 1s = machine loses */
    goto line_940;

line_800:
    bc_print_str_ln("MACHINE LOSES");
    goto line_1640;

line_920:
    /* Exactly 2 non-empty piles */
    if (a[d[1]] == 1) goto line_820;  /* One is size 1 = machine wins */
    if (a[d[2]] == 1) goto line_820;
    /* Both > 1, continue with strategy */

line_940:
    /* Lines 940-1010: Calculate binary representation of all piles */
    for (i = 1; i <= n; i++) {
        e = a[i];
        for (j = 0; j <= 10; j++) {
            f = e / 2.0;
            b[i][j] = 2.0 * (f - bc_int(f));
            e = bc_int(f);
        }
    }

    /* Lines 1020-1130: Find pile to reduce using XOR strategy */
    g = 0;
    for (j = 10; j >= 0; j--) {
        c = 0;
        h = 0;
        for (i = 1; i <= n; i++) {
            if (b[i][j] == 0) continue;
            c = c + 1;
            if (a[i] <= h) continue;
            h = a[i];
            g = i;
        }
        if ((c % 2) != 0) goto line_1190;  /* Odd count = found our target */
    }

    /* Lines 1140-1180: No winning move, make random move */
    do {
        e = bc_int(n * bc_rnd() + 1);
    } while (a[(int)e] == 0);
    f = bc_int(a[(int)e] * bc_rnd() + 1);
    a[(int)e] = a[(int)e] - f;
    goto line_1380;

line_1190:
    /* Lines 1190-1280: Calculate optimal reduction for pile G */
    a[g] = 0;
    for (j = 0; j <= 10; j++) {
        b[g][j] = 0;
        c = 0;
        for (i = 1; i <= n; i++) {
            if (b[i][j] == 0) continue;
            c = c + 1;
        }
        a[g] = a[g] + 2.0 * ((double)(c % 2)) * pow(2.0, j);
    }

    /* Lines 1290-1370: Adjustment for W=2 (avoid last) mode */
    if (w == 1) goto line_1380;

    c = 0;
    for (i = 1; i <= n; i++) {
        if (a[i] > 1) goto line_1380;
        if (a[i] == 0) continue;
        c = c + 1;
    }
    /* All piles now have size 0 or 1 */
    if ((c % 2) != 0) goto line_1380;  /* Odd = OK */
    /* Even number of 1s - flip our pile between 0 and 1 */
    a[g] = 1 - a[g];

line_1380:
    /* Print pile status */
    print_piles();

    /* Lines 1420-1440: Check game over for W=1 mode */
    if (w == 2) goto line_1450;
    z = check_all_empty();
    if (z == 1) goto line_820;  /* Machine wins */

line_1450:
    /* Lines 1450-1530: Get player's move */
    bc_print_str("YOUR MOVE - PILE, NUMBER TO BE REMOVED");
    x_val = bc_input_num_default();
    /* Need to get second value - in BASIC this was INPUT X,Y */
    y_val = bc_input_num_default();
    x = (int)x_val;
    y = (int)y_val;

    if (x > n || x < 1 || x != (int)x_val) goto line_1450;
    if (y > a[x] || y < 1 || y != (int)y_val) goto line_1450;

    /* Line 1530: Apply player's move */
    a[x] = a[x] - y;

    /* Lines 1540-1550: Check if game over after player move */
    z = check_all_empty();
    if (z == 1) goto line_800;  /* Machine loses (player took last) */

    goto line_700;

line_1640:
    /* Lines 1640-1730: Play again? */
    bc_print_str("do you want to play another game");
line_1650:
    q9_str = bc_input_str_default();
    if (strcmp(q9_str, "YES") == 0 || strcmp(q9_str, "yes") == 0) {
        goto line_440;
    }
    if (strcmp(q9_str, "NO") == 0 || strcmp(q9_str, "no") == 0) {
        goto line_1730;
    }
    bc_print_str_ln("PLEASE.  YES OR NO.");
    goto line_1650;

line_1730:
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
