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

static int c_pins[16];          /* C(15) - Pin status array */
static int a_scores[101][7];    /* A(100,6) - Score storage */

static void run_game(void) {
    int r_players;      /* Number of players */
    int f;              /* Current frame */
    int p;              /* Current player */
    int m;              /* Pins knocked down in previous ball */
    int b;              /* Ball number (1 or 2) */
    int q;              /* Score type: 0=normal, 1=error, 2=spare, 3=strike */
    int i, j;
    int k;              /* Pin counter for display */
    int d;              /* Total pins down */
    int x;              /* Random number */
    char z_str[256];    /* Instructions response */
    char n_str[256];    /* Roll input */
    char a_str[256];    /* Another game response */

    /* Initialize compatibility layer */
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(34);
    bc_print_str_ln("BOWL");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 360-630: Welcome messages */
    bc_print_str_ln("WELCOME TO THE ALLEY");
    bc_print_str_ln("BRING YOUR FRIENDS");
    bc_print_str_ln("OKAY LET'S FIRST GET ACQUAINTED");
    bc_print_str_ln("");
    bc_print_str_ln("THE INSTRUCTIONS (Y/N)");
    strcpy(z_str, bc_input_str_default());

    /* Line 900: IF Z$="Y" THEN 990 */
    if (strcmp(z_str, "Y") == 0) goto line_990;
    /* Line 960: IF Z$="N" THEN 1530 */
    if (strcmp(z_str, "N") == 0) goto line_1530;
    /* If neither, fall through to instructions anyway */

line_990:
    /* Lines 990-1440: Instructions */
    bc_print_str_ln("THE GAME OF BOWLING TAKES MIND AND SKILL.DURING THE GAME");
    bc_print_str_ln("THE COMPUTER WILL KEEP SCORE.YOU MAY COMPETE WITH");
    bc_print_str_ln("OTHER PLAYERS[UP TO FOUR].YOU WILL BE PLAYING TEN FRAMES");
    bc_print_str_ln("ON THE PIN DIAGRAM 'O' MEANS THE PIN IS DOWN...'+' MEANS THE");
    bc_print_str_ln("PIN IS STANDING.AFTER THE GAME THE COMPUTER WILL SHOW YOUR");
    bc_print_str_ln("SCORES .");

line_1530:
    /* Line 1530: PRINT "FIRST OF ALL...HOW MANY ARE PLAYING"; */
    bc_print_str("FIRST OF ALL...HOW MANY ARE PLAYING");
    r_players = (int)bc_input_num_default();

    /* Line 1710-1800 */
    bc_print_ln();
    bc_print_str_ln("VERY GOOD...");

    /* Line 1890: Initialize score array */
    for (i = 1; i <= 100; i++) {
        for (j = 1; j <= 6; j++) {
            a_scores[i][j] = 0;
        }
    }

    /* Line 1980: F=1 */
    f = 1;

line_2070:
    /* Line 2070: FOR P=1 TO R */
    for (p = 1; p <= r_players; p++) {
        /* Line 2160-2340: Initialize for player's turn */
        m = 0;
        b = 1;
        m = 0;
        q = 0;

        /* Line 2430: FOR I=1 TO 15: C(I)=0: NEXT I */
        for (i = 1; i <= 15; i++) {
            c_pins[i] = 0;
        }

line_2520:
        /* Line 2610: PRINT "TYPE ROLL TO GET THE BALL GOING." */
        bc_print_str_ln("TYPE ROLL TO GET THE BALL GOING.");
        strcpy(n_str, bc_input_str_default());

        /* Line 2790: K=0: D=0 */
        k = 0;
        d = 0;

        /* Lines 2880-3420: Ball generator using mod 15 system */
        for (i = 1; i <= 20; i++) {
            /* Line 2970: X=INT(RND(1)*100) */
            x = bc_int(bc_rnd() * 100);

            /* Lines 3060-3240: Find which pin zone */
            for (j = 1; j <= 10; j++) {
                /* Line 3150: IF X<15*J THEN 3330 */
                if (x < 15 * j) goto line_3330;
            }

line_3330:
            /* Line 3330: C(15*J-X)=1 */
            c_pins[15 * j - x] = 1;
        }

        /* Lines 3510-4500: Pin diagram display */
        /* Line 3600: PRINT "PLAYER:"P;"FRAME:";F"BALL:"B */
        bc_print_str("PLAYER:");
        bc_print_num_semi(p);
        bc_print_str(" FRAME:");
        bc_print_num_semi(f);
        bc_print_str(" BALL:");
        bc_print_num_ln(b);

        /* Lines 3690-4500: Draw pin diagram */
        for (i = 0; i <= 3; i++) {
            bc_print_ln();
            for (j = 1; j <= 4 - i; j++) {
                k = k + 1;
                /* Line 4050: IF C(K)=1 THEN 4320 */
                if (c_pins[k] == 1) {
                    bc_tab(i);
                    bc_print_str("O ");
                } else {
                    bc_tab(i);
                    bc_print_str("+ ");
                }
            }
        }
        bc_print_str_ln("");

        /* Lines 4680-4950: Roll analysis */
        d = 0;
        for (i = 1; i <= 10; i++) {
            d = d + c_pins[i];
        }

        /* Line 5040: IF D-M <> 0 THEN 5220 */
        if (d - m == 0) {
            bc_print_str_ln("GUTTER!!");
        }

        /* Line 5220: IF B<>1 OR D<>10 THEN 5490 */
        if (b == 1 && d == 10) {
            bc_print_str_ln("STRIKE!!!!!");
            q = 3;
        }

        /* Line 5490: IF B<>2 OR D<>10 THEN 5760 */
        if (b == 2 && d == 10) {
            bc_print_str_ln("SPARE!!!!");
            q = 2;
        }

        /* Line 5760: IF B<>2 OR D>=10 THEN 6030 */
        if (b == 2 && d < 10) {
            bc_print_str_ln("ERROR!!!");
            q = 1;
        }

        /* Line 6030: IF B<>1 OR D>=10 THEN 6210 */
        if (b == 1 && d < 10) {
            bc_print_str_ln("ROLL YOUR 2ND BALL");
        }

        /* Line 6300 */
        bc_print_ln();

        /* Line 6390: A(F*P,B)=D */
        a_scores[f * p][b] = d;

        /* Line 6480: IF B=2 THEN 7020 */
        if (b == 2) goto line_7020;

        /* Line 6570: B=2 */
        b = 2;
        /* Line 6660: M=D */
        m = d;

        /* Line 6750: IF Q=3 THEN 6210 (strike - skip 2nd ball storage) */
        if (q == 3) goto line_6210;

        /* Line 6840: A(F*P,B)=D-M */
        a_scores[f * p][b] = d - m;

        /* Line 6930: IF Q=0 THEN 2520 (no strike/spare, roll 2nd ball) */
        if (q == 0) goto line_2520;

line_6210:
        ;  /* Continue */

line_7020:
        /* Line 7020: A(F*P,3)=Q */
        a_scores[f * p][3] = q;

        /* Line 7110: NEXT P */
    }

    /* Line 7200: F=F+1 */
    f = f + 1;

    /* Line 7290: IF F<11 THEN 2070 */
    if (f < 11) goto line_2070;

    /* Lines 7295-7650: Print final scores header */
    bc_print_str_ln("FRAMES");
    for (i = 1; i <= 10; i++) {
        bc_print_num_semi(i);
    }
    bc_print_ln();

    /* Lines 7740-8370: Print scores for each player */
    for (p = 1; p <= r_players; p++) {
        for (i = 1; i <= 3; i++) {
            for (j = 1; j <= 10; j++) {
                bc_print_num_semi(a_scores[j * p][i]);
            }
            bc_print_ln();
        }
        bc_print_ln();
    }

    /* Lines 8460-8640: Another game? */
    bc_print_str_ln("DO YOU WANT ANOTHER GAME");
    strcpy(a_str, bc_input_str_default());

    /* Line 8640: IF LEFT$(A$,1)="Y" THEN 2610 */
    if (bc_len(a_str) > 0 && a_str[0] == 'Y') {
        /* Reset for new game */
        f = 1;
        for (i = 1; i <= 100; i++) {
            for (j = 1; j <= 6; j++) {
                a_scores[i][j] = 0;
            }
        }
        goto line_2070;
    }

    /* Line 8730: END */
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
