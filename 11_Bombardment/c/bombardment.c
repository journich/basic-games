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
#include "basic_compat.h"

/* Game state */
static int m_array[101];  /* M(100) - Array to track computer's previous guesses */

static void run_game(void) {
    int r;
    int i;
    int c, d, e, f;     /* Computer's platoon positions */
    int g, h, k, l;     /* Player's platoon positions */
    int y;              /* Player's missile target */
    int m;              /* Computer's missile target */
    int x;              /* Computer's current target being checked */
    int p;              /* Counter for computer's guesses */
    int n;              /* Previous guess count */
    int t;              /* Loop counter for checking duplicate guesses */
    int q;              /* Player's hits on computer */
    int z;              /* Computer's hits on player */

    /* Initialize compatibility layer */
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(33);
    bc_print_str_ln("BOMBARDMENT");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 100-200: Instructions */
    bc_print_str_ln("YOU ARE ON A BATTLEFIELD WITH 4 PLATOONS AND YOU");
    bc_print_str_ln("HAVE 25 OUTPOSTS AVAILABLE WHERE THEY MAY BE PLACED.");
    bc_print_str_ln("YOU CAN ONLY PLACE ONE PLATOON AT ANY ONE OUTPOST.");
    bc_print_str_ln("THE COMPUTER DOES THE SAME WITH ITS FOUR PLATOONS.");
    bc_print_ln();
    bc_print_str_ln("THE OBJECT OF THE GAME IS TO FIRE MISSLES AT THE");
    bc_print_str_ln("OUTPOSTS OF THE COMPUTER.  IT WILL DO THE SAME TO YOU.");
    bc_print_str_ln("THE ONE WHO DESTROYS ALL FOUR OF THE ENEMY'S PLATOONS");
    bc_print_str_ln("FIRST IS THE WINNER.");
    bc_print_ln();
    bc_print_str_ln("GOOD LUCK... AND TELL US WHERE YOU WANT THE BODIES SENT!");
    bc_print_ln();
    bc_print_str_ln("TEAR OFF MATRIX AND USE IT TO CHECK OFF THE NUMBERS.");

    /* Line 220: FOR R=1 TO 5: PRINT: NEXT R */
    for (r = 1; r <= 5; r++) {
        bc_print_ln();
    }

    /* Lines 260-300: Print the 5x5 matrix */
    /* DIM M(100) - already allocated */
    for (r = 1; r <= 5; r++) {
        i = (r - 1) * 5 + 1;
        bc_print_num_comma(i);
        bc_print_num_comma(i + 1);
        bc_print_num_comma(i + 2);
        bc_print_num_comma(i + 3);
        bc_print_num_ln(i + 4);
    }

    /* Line 350: FOR R=1 TO 10: PRINT: NEXT R */
    for (r = 1; r <= 10; r++) {
        bc_print_ln();
    }

    /* Lines 380-470: Generate 4 unique random positions for computer */
line_380:
    c = bc_int(bc_rnd() * 25) + 1;
line_390:
    d = bc_int(bc_rnd() * 25) + 1;
line_400:
    e = bc_int(bc_rnd() * 25) + 1;
line_410:
    f = bc_int(bc_rnd() * 25) + 1;

    if (c == d) goto line_390;
    if (c == e) goto line_400;
    if (c == f) goto line_410;
    if (d == e) goto line_400;
    if (d == f) goto line_410;
    if (e == f) goto line_410;

    /* Line 480-490: Get player's positions */
    bc_print_str("WHAT ARE YOUR FOUR POSITIONS");
    /* INPUT G,H,K,L */
    g = (int)bc_input_num_default();
    h = (int)bc_input_num_default();
    k = (int)bc_input_num_default();
    l = (int)bc_input_num_default();

    bc_print_ln();  /* Line 495 */

    /* Initialize counters */
    p = 0;
    q = 0;
    z = 0;

line_500:
    /* Line 500-510: Get player's missile target */
    bc_print_str("WHERE DO YOU WISH TO FIRE YOUR MISSLE");
    y = (int)bc_input_num_default();

    /* Lines 520-550: Check if player hit any computer position */
    if (y == c) goto line_710;
    if (y == d) goto line_710;
    if (y == e) goto line_710;
    if (y == f) goto line_710;
    goto line_630;  /* Miss */

line_570:
    /* Line 570-575: Computer picks a random target */
    m = bc_int(bc_rnd() * 25) + 1;
    goto line_1160;

line_580:
    /* Lines 580-610: Check if computer hit player */
    if (x == g) goto line_920;
    if (x == h) goto line_920;
    if (x == l) goto line_920;
    if (x == k) goto line_920;
    goto line_670;  /* Computer missed */

line_630:
    /* Line 630-640: Player missed */
    bc_print_str_ln("HA, HA YOU MISSED. MY TURN NOW:");
    bc_print_ln();
    bc_print_ln();
    goto line_570;

line_670:
    /* Line 670-680: Computer missed */
    bc_print_str("I MISSED YOU, YOU DIRTY RAT. I PICKED");
    bc_print_num_semi(m);
    bc_print_str_ln(". YOUR TURN:");
    bc_print_ln();
    bc_print_ln();
    goto line_500;

line_710:
    /* Lines 710-860: Player scored a hit */
    q = q + 1;
    if (q == 4) goto line_890;

    bc_print_str_ln("YOU GOT ONE OF MY OUTPOSTS!");

    if (q == 1) goto line_770;
    if (q == 2) goto line_810;
    if (q == 3) goto line_850;

line_770:
    bc_print_str_ln("ONE DOWN, THREE TO GO.");
    bc_print_ln();
    bc_print_ln();
    goto line_570;

line_810:
    bc_print_str_ln("TWO DOWN, TWO TO GO.");
    bc_print_ln();
    bc_print_ln();
    goto line_570;

line_850:
    bc_print_str_ln("THREE DOWN, ONE TO GO.");
    bc_print_ln();
    bc_print_ln();
    goto line_570;

line_890:
    /* Lines 890-910: Player wins */
    bc_print_str_ln("YOU GOT ME, I'M GOING FAST. BUT I'LL GET YOU WHEN");
    bc_print_str_ln("MY TRANSISTO&S RECUP%RA*E!");
    goto line_1235;

line_920:
    /* Lines 920-1080: Computer scored a hit */
    z = z + 1;
    if (z == 4) goto line_1110;

    bc_print_str("I GOT YOU. IT WON'T BE LONG NOW. POST");
    bc_print_num_semi(x);
    bc_print_str_ln(" WAS HIT.");

    if (z == 1) goto line_990;
    if (z == 2) goto line_1030;
    if (z == 3) goto line_1070;

line_990:
    bc_print_str_ln("YOU HAVE ONLY THREE OUTPOSTS LEFT.");
    bc_print_ln();
    bc_print_ln();
    goto line_500;

line_1030:
    bc_print_str_ln("YOU HAVE ONLY TWO OUTPOSTS LEFT.");
    bc_print_ln();
    bc_print_ln();
    goto line_500;

line_1070:
    bc_print_str_ln("YOU HAVE ONLY ONE OUTPOST LEFT.");
    bc_print_ln();
    bc_print_ln();
    goto line_500;

line_1110:
    /* Lines 1110-1150: Computer wins */
    bc_print_str("YOU'RE DEAD. YOUR LAST OUTPOST WAS AT");
    bc_print_num_semi(x);
    bc_print_str_ln(". HA, HA, HA.");
    bc_print_str_ln("BETTER LUCK NEXT TIME.");
    goto line_1235;

line_1160:
    /* Lines 1160-1230: Computer checks if it already guessed this position */
    p = p + 1;
    n = p - 1;
    for (t = 1; t <= n; t++) {
        if (m == m_array[t]) goto line_570;  /* Already guessed, pick again */
    }
    x = m;
    m_array[p] = m;
    goto line_580;

line_1235:
    /* Line 1235: END */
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
