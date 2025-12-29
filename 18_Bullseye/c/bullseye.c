/*
 * Bullseye - C Port
 * From "BASIC Computer Games" by David Ahl
 *
 * C port using the Altair-C-Basic compatibility layer for
 * 100% output compatibility with the original BASIC version.
 *
 * A dart throwing game where up to 20 players compete to reach
 * 200 points first. Different throwing styles have different
 * risk/reward profiles.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basic_compat.h"

static void run_game(void) {
    char a_str[21][256];    /* Player names (1-20) */
    int s[21];              /* Player scores (1-20) */
    int w[11];              /* Winners (1-10) */
    int n;                  /* Number of players */
    int m;                  /* Number of winners */
    int r;                  /* Round number */
    int i, t, b_val;
    double p1, p2, p3, p4, u;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 5-20: Title */
    bc_tab(32); bc_print_str_ln("BULLSEYE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    /* Line 30-50: Instructions */
    bc_print_str_ln("IN THIS GAME, UP TO 20 PLAYERS THROW DARTS AT A TARGET");
    bc_print_str_ln("WITH 10, 20, 30, AND 40 POINT ZONES.  THE OBJECTIVE IS");
    bc_print_str("TO GET 200 POINTS.");
    bc_print_ln();

    /* Line 60-90: Throw descriptions */
    bc_print_str("THROW"); bc_tab(20); bc_print_str("DESCRIPTION"); bc_tab(45); bc_print_str_ln("PROBABLE SCORE");
    bc_print_str(" 1"); bc_tab(20); bc_print_str("FAST OVERARM"); bc_tab(45); bc_print_str_ln("BULLSEYE OR COMPLETE MISS");
    bc_print_str(" 2"); bc_tab(20); bc_print_str("CONTROLLED OVERARM"); bc_tab(45); bc_print_str_ln("10, 20 OR 30 POINTS");
    bc_print_str(" 3"); bc_tab(20); bc_print_str("UNDERARM"); bc_tab(45); bc_print_str_ln("ANYTHING");
    bc_print_ln();

    /* Line 100: Initialize */
    m = 0;
    r = 0;
    for (i = 1; i <= 20; i++) {
        s[i] = 0;
    }

    /* Line 110: Get number of players */
    n = (int)bc_input_num("HOW MANY PLAYERS");
    bc_print_ln();

    /* Line 120-140: Get player names */
    for (i = 1; i <= n; i++) {
        bc_print_str("NAME OF PLAYER #");
        bc_print_num(i);
        strcpy(a_str[i], bc_input_str_default());
    }

line_150:
    /* Line 150: New round */
    r = r + 1;
    bc_print_ln();
    bc_print_str("ROUND");
    bc_print_num_ln(r);
    bc_print_str_ln("---------");

    /* Line 160-290: Each player's turn */
    for (i = 1; i <= n; i++) {
line_170:
        bc_print_ln();
        bc_print_str(a_str[i]);
        bc_print_str("'S THROW");
        t = (int)bc_input_num_default();

        /* Line 180: Validate input */
        if (t < 1 || t > 3) {
            bc_print_str_ln("INPUT 1, 2, OR 3!");
            goto line_170;
        }

        /* Line 190-220: Set probabilities based on throw type */
        if (t == 1) {
            /* Fast overarm */
            p1 = 0.65; p2 = 0.55; p3 = 0.5; p4 = 0.5;
        } else if (t == 2) {
            /* Controlled overarm */
            p1 = 0.99; p2 = 0.77; p3 = 0.43; p4 = 0.01;
        } else {
            /* Underarm - note: line 200 uses same values as 220 for t==3 */
            p1 = 0.65; p2 = 0.55; p3 = 0.5; p4 = 0.5;
        }

        /* Line 230: Generate random number */
        u = bc_rnd();

        /* Line 240-280: Determine result */
        if (u >= p1) {
            bc_print_str_ln("BULLSEYE!!  40 POINTS!");
            b_val = 40;
        } else if (u >= p2) {
            bc_print_str_ln("30-POINT ZONE!");
            b_val = 30;
        } else if (u >= p3) {
            bc_print_str_ln("20-POINT ZONE");
            b_val = 20;
        } else if (u >= p4) {
            bc_print_str_ln("WHEW!  10 POINTS.");
            b_val = 10;
        } else {
            bc_print_str_ln("MISSED THE TARGET!  TOO BAD.");
            b_val = 0;
        }

        /* Line 290: Update and print score */
        s[i] = s[i] + b_val;
        bc_print_str("TOTAL SCORE =");
        bc_print_num_ln(s[i]);
    }

    /* Line 300-320: Check for winners */
    for (i = 1; i <= n; i++) {
        if (s[i] >= 200) {
            m = m + 1;
            w[m] = i;
        }
    }

    /* Line 330: Continue if no winners */
    if (m == 0) goto line_150;

    /* Line 340-350: Announce winners */
    bc_print_ln();
    bc_print_str_ln("WE HAVE A WINNER!!");
    bc_print_ln();

    for (i = 1; i <= m; i++) {
        bc_print_str(a_str[w[i]]);
        bc_print_str(" SCORED");
        bc_print_num(s[w[i]]);
        bc_print_str_ln("POINTS.");
    }

    bc_print_ln();
    bc_print_str_ln("THANKS FOR THE GAME.");

    basic_compat_cleanup();
}

/*
 * RND test mode - outputs N random numbers for comparison testing.
 * Run with: ./bullseye --rnd-test <count>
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
