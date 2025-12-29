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

/* Global variables matching BASIC program */
static int a[25][71];           /* A(24,70) - cell grid, 1-indexed */
static char b_str[25][256];     /* B$(24) - input strings */
static int x1, y1, x2, y2;      /* Boundaries */
static int x3, y3, x4, y4;      /* New boundaries */
static int g;                   /* Generation counter */
static int p;                   /* Population */
static int i9;                  /* Invalid flag */
static int c;                   /* Line counter */
static int l;                   /* Max length */

static void run_game(void) {
    int x, y, i, j, count;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 2-6: Title */
    bc_tab(34); bc_print_str_ln("LIFE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 8: Instructions */
    bc_print_str_ln("ENTER YOUR PATTERN:");

    /* Line 9: Initialize boundaries */
    x1 = 1; y1 = 1; x2 = 24; y2 = 70;

    /* Line 10: DIM A(24,70),B$(24) - already done with static arrays */

    /* Initialize arrays */
    for (x = 0; x <= 24; x++) {
        for (y = 0; y <= 70; y++) {
            a[x][y] = 0;
        }
        b_str[x][0] = '\0';
    }

    /* Line 20: C=1 */
    c = 1;

    /* Line 30-70: Input pattern */
line_30:
    strcpy(b_str[c], bc_input_str_default());

    /* Line 40: Check for DONE */
    if (strcmp(b_str[c], "DONE") == 0) {
        b_str[c][0] = '\0';
        goto line_80;
    }

    /* Line 50: Replace leading '.' with space */
    if (bc_len(b_str[c]) > 0 && b_str[c][0] == '.') {
        char temp[256];
        strcpy(temp, " ");
        strcat(temp, bc_right(b_str[c], bc_len(b_str[c]) - 1));
        strcpy(b_str[c], temp);
    }

    /* Line 60: Increment counter */
    c = c + 1;

    /* Line 70: Loop back */
    goto line_30;

line_80:
    /* Line 80: Adjust C, initialize L */
    c = c - 1;
    l = 0;

    /* Line 90-110: Find max length */
    for (x = 1; x <= c - 1; x++) {
        if (bc_len(b_str[x]) > l) {
            l = bc_len(b_str[x]);
        }
    }

    /* Line 120-130: Calculate starting position */
    x1 = 11 - c / 2;
    y1 = 33 - l / 2;

    /* Line 140-180: Convert pattern to grid */
    p = 0;
    for (x = 1; x <= c; x++) {
        for (y = 1; y <= bc_len(b_str[x]); y++) {
            const char *ch = bc_mid(b_str[x], y, 1);
            if (ch[0] != ' ') {
                a[x1 + x][y1 + y] = 1;
                p = p + 1;
            }
        }
    }

    /* Line 200: Print blank lines */
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    g = 0;  /* Initialize generation */
    i9 = 0; /* Initialize invalid flag */

line_210:
    /* Line 210: Print generation and population */
    bc_print_str("GENERATION:"); bc_print_num_comma((double)g);
    bc_print_str("POPULATION:"); bc_print_num_semi((double)p);
    if (i9) {
        bc_print_str("INVALID!");
    }

    /* Line 215: Reset boundaries and population for next scan */
    x3 = 24; y3 = 70; x4 = 1; y4 = 1; p = 0;

    /* Line 220: Increment generation */
    g = g + 1;

    /* Line 225: Print leading blank lines */
    for (x = 1; x <= x1 - 1; x++) {
        bc_print_ln();
    }

    /* Line 230-290: Display grid */
    for (x = x1; x <= x2; x++) {
        /* Line 240: New line for this row */
        bc_print_ln();

        for (y = y1; y <= y2; y++) {
            /* Line 253: Check for dying cell */
            if (a[x][y] == 2) {
                a[x][y] = 0;
                goto line_270;
            }

            /* Line 256: Check for new birth */
            if (a[x][y] == 3) {
                a[x][y] = 1;
                goto line_261;
            }

            /* Line 260: Check for live cell */
            if (a[x][y] != 1) {
                goto line_270;
            }

line_261:
            /* Line 261: Print live cell */
            bc_tab(y);
            bc_print_str("*");

            /* Line 262-268: Update boundaries */
            if (x < x3) x3 = x;
            if (x > x4) x4 = x;
            if (y < y3) y3 = y;
            if (y > y4) y4 = y;

line_270:
            ; /* Continue to next cell */
        }
    }

    /* Line 295: Print trailing blank lines */
    for (x = x2 + 1; x <= 24; x++) {
        bc_print_ln();
    }

    /* Line 299: Update boundaries */
    x1 = x3; x2 = x4; y1 = y3; y2 = y4;

    /* Line 301-307: Check for boundary violations */
    i9 = 0;
    if (x1 < 3) { x1 = 3; i9 = -1; }
    if (x2 > 22) { x2 = 22; i9 = -1; }
    if (y1 < 3) { y1 = 3; i9 = -1; }
    if (y2 > 68) { y2 = 68; i9 = -1; }

    /* Line 309: Reset population */
    p = 0;

    /* Line 500-630: Apply Game of Life rules */
    for (x = x1 - 1; x <= x2 + 1; x++) {
        for (y = y1 - 1; y <= y2 + 1; y++) {
            /* Line 520: Count neighbors */
            count = 0;

            for (i = x - 1; i <= x + 1; i++) {
                for (j = y - 1; j <= y + 1; j++) {
                    /* Line 550: Count live or dying cells */
                    if (a[i][j] == 1 || a[i][j] == 2) {
                        count = count + 1;
                    }
                }
            }

            /* Line 580-620: Apply rules */
            if (a[x][y] == 0) {
                /* Line 610: Dead cell - birth if exactly 3 neighbors */
                if (count == 3) {
                    a[x][y] = 3;  /* Mark for birth */
                    p = p + 1;
                }
            } else {
                /* Line 590: Live cell - dies if <3 or >4 neighbors */
                if (count < 3 || count > 4) {
                    a[x][y] = 2;  /* Mark for death */
                } else {
                    /* Line 595: Cell survives */
                    p = p + 1;
                }
            }
        }
    }

    /* Line 635: Expand boundaries */
    x1 = x1 - 1; y1 = y1 - 1; x2 = x2 + 1; y2 = y2 + 1;

    /* Line 640: Loop back to display */
    goto line_210;

    /* Line 650: END - never reached in this infinite loop game */
    basic_compat_cleanup();
}

/*
 * RND test mode - outputs N random numbers for comparison testing.
 * Run with: ./life --rnd-test <count>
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
