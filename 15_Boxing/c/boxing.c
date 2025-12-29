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

static void run_game(void) {
    int j;              /* Computer's round wins */
    int l;              /* Player's round wins */
    int b;              /* Player's best punch (1-4) */
    int d;              /* Player's vulnerability (1-4) */
    int b1;             /* Computer's best punch */
    int d1;             /* Computer's vulnerability */
    int r;              /* Round number */
    int r1;             /* Turn counter within round */
    int x;              /* Player's accumulated damage */
    int y;              /* Computer's accumulated damage */
    int i;              /* Random: who attacks */
    int p;              /* Player's punch choice */
    int j7;             /* Computer's punch choice */
    int c;              /* Random hit check */
    int x3;             /* Random hit check for swing */
    int h1;             /* Random hit check for hook */
    int d5;             /* Random hit check for uppercut */
    int z4;             /* Random hit check for jab */
    int r6;             /* Random hit check for computer swing */
    int q4;             /* Random hit check for computer uppercut */
    char j_str[256];    /* Opponent name */
    char l_str[256];    /* Player's boxer name */

    /* Initialize compatibility layer */
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 1-3: Title */
    bc_tab(33);
    bc_print_str_ln("BOXING");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 4 */
    bc_print_str_ln("BOXING OLYMPIC STYLE (3 ROUNDS -- 2 OUT OF 3 WINS)");

    /* Lines 5-6: Initialize win counters */
    j = 0;
    l = 0;

    /* Line 8 */
    bc_print_ln();

    /* Lines 10-40: Get boxer names */
    bc_print_str("WHAT IS YOUR OPPONENT'S NAME");
    strcpy(j_str, bc_input_str_default());

    bc_print_str("INPUT YOUR MAN'S NAME");
    strcpy(l_str, bc_input_str_default());

    /* Lines 50-80: Explain punches and get player's boxer stats */
    bc_print_str_ln("DIFFERENT PUNCHES ARE: (1) FULL SWING; (2) HOOK; (3) UPPERCUT; (4) JAB.");
    bc_print_str("WHAT IS YOUR MANS BEST");
    b = (int)bc_input_num_default();

    bc_print_str("WHAT IS HIS VULNERABILITY");
    d = (int)bc_input_num_default();

    /* Lines 90-110: Generate computer's stats */
line_90:
    b1 = bc_int(4 * bc_rnd() + 1);
    d1 = bc_int(4 * bc_rnd() + 1);
    if (b1 == d1) goto line_90;

    /* Line 120: Announce computer's advantage */
    bc_print_str(j_str);
    bc_print_str("'S ADVANTAGE IS");
    bc_print_num_semi(b1);
    bc_print_str_ln(" AND VULNERABILITY IS SECRET.");
    bc_print_ln();

    /* Lines 130-960: Main game loop - 3 rounds */
    for (r = 1; r <= 3; r++) {
        /* Line 140: IF J>= 2 THEN 1040 */
        if (j >= 2) goto line_1040;
        /* Line 150: IF L>=2 THEN 1060 */
        if (l >= 2) goto line_1060;

        /* Lines 160-170: Initialize round */
        x = 0;
        y = 0;

        /* Line 180 */
        bc_print_str("ROUND");
        bc_print_num_semi(r);
        bc_print_str_ln(" BEGINS...");

        /* Lines 185-950: 7 turns per round */
        for (r1 = 1; r1 <= 7; r1++) {
            /* Line 190: I=INT(10*RND(1)+1) */
            i = bc_int(10 * bc_rnd() + 1);

            /* Line 200: IF I>5 THEN 600 (computer attacks) */
            if (i > 5) goto line_600;

            /* Lines 210-590: Player attacks */
            bc_print_str(l_str);
            bc_print_str("'S PUNCH");
            p = (int)bc_input_num_default();

            /* Line 221-222: Check if using best punch */
            if (p == b) {
                x = x + 2;
            }

            /* Lines 230-590: Handle player's punch */
            if (p == 1) goto line_340;
            if (p == 2) goto line_450;
            if (p == 3) goto line_520;

            /* Line 270: JAB (p == 4 or default) */
            bc_print_str(l_str);
            bc_print_str(" JABS AT ");
            bc_print_str(j_str);
            bc_print_str("'S HEAD ");

            /* Line 271: IF D1=4 THEN 290 */
            if (d1 == 4) goto line_290;

            /* Line 275 */
            c = bc_int(8 * bc_rnd() + 1);
            /* Line 280: IF C<4 THEN 310 */
            if (c < 4) goto line_310;

line_290:
            x = x + 3;
            goto line_300;

line_310:
            bc_print_str_ln("IT'S BLOCKED.");
            goto line_300;

line_340:
            /* FULL SWING */
            bc_print_str(l_str);
            bc_print_str(" SWINGS AND ");
            /* Line 341: IF D1=4 THEN 410 - Note: should be D1=1 for swing */
            if (d1 == 1) goto line_410;

            /* Line 345 */
            x3 = bc_int(30 * bc_rnd() + 1);
            /* Line 350: IF X3<10 THEN 410 */
            if (x3 < 10) goto line_410;

            /* Line 360 */
            bc_print_str("HE MISSES ");
            bc_print_ln();

            /* Line 375: IF X=1 THEN 950 */
            if (x == 1) goto line_950;

            bc_print_ln();
            bc_print_ln();
            goto line_300;

line_410:
            bc_print_str_ln("HE CONNECTS!");
            /* Line 420: IF X>35 THEN 980 */
            if (x > 35) goto line_980;
            x = x + 15;
            goto line_300;

line_450:
            /* HOOK */
            bc_print_str(l_str);
            bc_print_str(" GIVES THE HOOK... ");
            /* Line 455: IF D1=2 THEN 480 */
            if (d1 == 2) goto line_480;

            /* Line 460 */
            h1 = bc_int(2 * bc_rnd() + 1);
            /* Line 470: IF H1=1 THEN 500 */
            if (h1 == 1) goto line_500;

            /* Line 475 */
            bc_print_str_ln("CONNECTS...");

line_480:
            x = x + 7;
            goto line_300;

line_500:
            bc_print_str_ln("BUT IT'S BLOCKED!!!!!!!!!!!!!");
            goto line_300;

line_520:
            /* UPPERCUT */
            bc_print_str(l_str);
            bc_print_str(" TRIES AN UPPERCUT ");
            /* Line 530: IF D1=3 THEN 570 */
            if (d1 == 3) goto line_570;

            /* Line 540 */
            d5 = bc_int(100 * bc_rnd() + 1);
            /* Line 550: IF D5<51 THEN 570 */
            if (d5 < 51) goto line_570;

            /* Line 560 */
            bc_print_str_ln("AND IT'S BLOCKED (LUCKY BLOCK!)");
            goto line_300;

line_570:
            bc_print_str_ln("AND HE CONNECTS!");
            x = x + 4;
            goto line_300;

line_600:
            /* Lines 600-940: Computer attacks */
            j7 = bc_int(4 * bc_rnd() + 1);

            /* Line 601-602: Check if using best punch */
            if (j7 == b1) {
                y = y + 2;
            }

            /* Lines 610-920: Handle computer's punch */
            if (j7 == 1) goto line_720;
            if (j7 == 2) goto line_810;
            if (j7 == 3) goto line_860;

            /* Line 640: JAB (j7 == 4 or default) */
            bc_print_str(j_str);
            bc_print_str(" JABS AND ");
            /* Line 645: IF D=4 THEN 700 */
            if (d == 4) goto line_700;

            /* Line 650 */
            z4 = bc_int(7 * bc_rnd() + 1);
            /* Line 655: IF Z4>4 THEN 690 */
            if (z4 > 4) goto line_690;

            /* Line 660 */
            bc_print_str_ln("IT'S BLOCKED!");
            goto line_300;

line_690:
            bc_print_str_ln(" BLOOD SPILLS !!!");

line_700:
            y = y + 5;
            goto line_300;

line_720:
            /* Computer FULL SWING */
            bc_print_str(j_str);
            bc_print_str(" TAKES A FULL SWING AND");
            /* Line 730: IF D=1 THEN 770 */
            if (d == 1) goto line_770;

            /* Line 740 */
            r6 = bc_int(60 * bc_rnd() + 1);
            /* Line 745: IF R6 <30 THEN 770 */
            if (r6 < 30) goto line_770;

            /* Line 750 */
            bc_print_str_ln(" IT'S BLOCKED!");
            goto line_300;

line_770:
            bc_print_str_ln(" POW!!!!! HE HITS HIM RIGHT IN THE FACE!");
            /* Line 780: IF Y>35 THEN 1010 */
            if (y > 35) goto line_1010;
            y = y + 15;
            goto line_300;

line_810:
            /* Computer HOOK */
            bc_print_str(j_str);
            bc_print_str(" GETS ");
            bc_print_str(l_str);
            bc_print_str_ln(" IN THE JAW (OUCH!)");
            y = y + 7;
            bc_print_str_ln("....AND AGAIN!");
            y = y + 5;
            /* Line 840: IF Y>35 THEN 1010 */
            if (y > 35) goto line_1010;
            bc_print_ln();
            /* Fall through to line 860 */

line_860:
            /* Computer UPPERCUT */
            bc_print_str(l_str);
            bc_print_str_ln(" IS ATTACKED BY AN UPPERCUT (OH,OH)...");
            /* Line 865: IF D=3 THEN 890 */
            if (d == 3) goto line_890;

            /* Line 870 */
            q4 = bc_int(200 * bc_rnd() + 1);
            /* Line 880: IF Q4>75 THEN 920 */
            if (q4 > 75) goto line_920;

line_890:
            bc_print_str("AND ");
            bc_print_str(j_str);
            bc_print_str_ln(" CONNECTS...");
            y = y + 8;
            goto line_300;

line_920:
            bc_print_str(" BLOCKS AND HITS ");
            bc_print_str(j_str);
            bc_print_str_ln(" WITH A HOOK.");
            x = x + 5;
            goto line_300;

line_300:
            ; /* Common continuation point */

line_950:
            ; /* End of turn - NEXT R1 */
        }

        /* Lines 951-956: Determine round winner */
        if (x > y) {
            bc_print_ln();
            bc_print_str(l_str);
            bc_print_str(" WINS ROUND");
            bc_print_num_ln(r);
            l = l + 1;
        } else {
            bc_print_ln();
            bc_print_str(j_str);
            bc_print_str(" WINS ROUND");
            bc_print_num_ln(r);
            j = j + 1;
        }

        /* Line 960: NEXT R - continue for loop */
    }

    /* Lines 961-962: Check for match winner after all rounds */
    if (j >= 2) goto line_1040;
    if (l >= 2) goto line_1060;
    /* This shouldn't happen in a 3-round match, but fall through */
    goto line_1080;

line_980:
    /* Player knockout win */
    bc_print_str(j_str);
    bc_print_str(" IS KNOCKED COLD AND ");
    bc_print_str(l_str);
    bc_print_str(" IS THE WINNER AND CHAMP!");
    goto line_1080;

line_1010:
    /* Computer knockout win */
    bc_print_str(l_str);
    bc_print_str(" IS KNOCKED COLD AND ");
    bc_print_str(j_str);
    bc_print_str(" IS THE WINNER AND CHAMP!");
    goto line_1080;

line_1040:
    /* Computer wins on points */
    bc_print_str(j_str);
    bc_print_str(" WINS (NICE GOING,");
    bc_print_str(j_str);
    bc_print_str(").");
    goto line_1080;

line_1060:
    /* Player wins on points */
    bc_print_str(l_str);
    bc_print_str_ln(" AMAZINGLY WINS!!");
    goto line_1080;

line_1080:
    /* Lines 1080-1110: Goodbye */
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("AND NOW GOODBYE FROM THE OLYMPIC ARENA.");
    bc_print_ln();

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
