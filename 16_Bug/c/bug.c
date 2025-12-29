/*
 * Bug - C Port
 * From "BASIC Computer Games" by David Ahl
 *
 * C port using the Altair-C-Basic compatibility layer for
 * 100% output compatibility with the original BASIC version.
 *
 * The game Bug is a dice-rolling game where you and the computer
 * race to build a complete bug. Each number on the die corresponds
 * to a body part, and certain parts must be acquired before others.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basic_compat.h"

/* Player's bug parts */
static int a = 0;  /* Feelers (0-2) */
static int b = 0;  /* Body (0-1) */
static int h = 0;  /* Head (0-1) */
static int l = 0;  /* Legs (0-6) */
static int n = 0;  /* Neck (0-1) */
static int t = 0;  /* Tail (0-1) */

/* Computer's bug parts */
static int p = 0;  /* Body */
static int q = 0;  /* Neck */
static int r = 0;  /* Head */
static int s = 0;  /* Feelers */
static int u = 0;  /* Tail */
static int v = 0;  /* Legs */

/* Game state */
static int c = 0;  /* Change flag (1 = no change this turn) */
static int y = 0;  /* Win flag */

/* Function prototypes */
static void print_head(void);
static void print_bugs(void);

/* GOSUB 2470 - Print head */
static void print_head(void) {
    bc_print_str_ln("        HHHHHHH");
    bc_print_str_ln("        H     H");
    bc_print_str_ln("        H O O H");
    bc_print_str_ln("        H     H");
    bc_print_str_ln("        H  V  H");
    bc_print_str_ln("        HHHHHHH");
}

/* Print the bug pictures */
static void print_bugs(void) {
    int z, x;

    bc_print_str_ln("*****YOUR BUG*****");
    bc_print_ln();
    bc_print_ln();

    /* Print feelers */
    if (a != 0) {
        for (z = 1; z <= 4; z++) {
            bc_tab(10);
            for (x = 1; x <= a; x++) {
                bc_print_str("A ");
            }
            bc_print_ln();
        }
    }

    /* Print head */
    if (h != 0) {
        print_head();
    }

    /* Print neck */
    if (n != 0) {
        for (z = 1; z <= 2; z++) {
            bc_print_str_ln("          N N");
        }
    }

    /* Print body */
    if (b != 0) {
        bc_print_str_ln("     BBBBBBBBBBBB");
        for (z = 1; z <= 2; z++) {
            bc_print_str_ln("     B          B");
        }
        if (t == 1) {
            bc_print_str_ln("TTTTTB          B");
        }
        bc_print_str_ln("     BBBBBBBBBBBB");
    }

    /* Print legs */
    if (l != 0) {
        for (z = 1; z <= 2; z++) {
            bc_tab(5);
            for (x = 1; x <= l; x++) {
                bc_print_str(" L");
            }
            bc_print_ln();
        }
    }

    /* Four blank lines */
    for (z = 1; z <= 4; z++) {
        bc_print_ln();
    }

    bc_print_str_ln("*****MY BUG*****");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Computer's feelers */
    if (s != 0) {
        for (z = 1; z <= 4; z++) {
            bc_tab(10);
            for (x = 1; x <= s; x++) {
                bc_print_str("F ");
            }
            bc_print_ln();
        }
    }

    /* Computer's head */
    if (r == 1) {
        print_head();
    }

    /* Computer's neck */
    if (q != 0) {
        bc_print_str_ln("          N N");
        bc_print_str_ln("          N N");
    }

    /* Computer's body */
    if (p != 0) {
        bc_print_str_ln("     BBBBBBBBBBBB");
        for (z = 1; z <= 2; z++) {
            bc_print_str_ln("     B          B");
        }
        if (u == 1) {
            bc_print_str_ln("TTTTTB          B");
        }
        bc_print_str_ln("     BBBBBBBBBBBB");
    }

    /* Computer's legs */
    if (v != 0) {
        for (z = 1; z <= 2; z++) {
            bc_tab(5);
            for (x = 1; x <= v; x++) {
                bc_print_str(" L");
            }
            bc_print_ln();
        }
    }
}

static void run_game(void) {
    int z_roll, x_roll;
    char z_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 10-30: Title */
    bc_tab(34); bc_print_str_ln("BUG");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    /* Line 50: Initialize variables (already done via static) */
    a = 0; b = 0; h = 0; l = 0; n = 0; p = 0; q = 0; r = 0; s = 0; t = 0; u = 0; v = 0; y = 0;

    /* Line 60-80: Introduction */
    bc_print_str_ln("THE GAME BUG");
    bc_print_str_ln("I HOPE YOU ENJOY THIS GAME.");
    bc_print_ln();

    /* Line 90-100: Ask for instructions */
    bc_print_str("DO YOU WANT INSTRUCTIONS");
    strcpy(z_str, bc_input_str_default());

    /* Line 110: Check if they want instructions */
    if (strcmp(z_str, "NO") == 0) goto line_300;

    /* Line 120-280: Print instructions */
    bc_print_str_ln("THE OBJECT OF BUG IS TO FINISH YOUR BUG BEFORE I FINISH");
    bc_print_str_ln("MINE. EACH NUMBER STANDS FOR A PART OF THE BUG BODY.");
    bc_print_str_ln("I WILL ROLL THE DIE FOR YOU, TELL YOU WHAT I ROLLED FOR YOU");
    bc_print_str_ln("WHAT THE NUMBER STANDS FOR, AND IF YOU CAN GET THE PART.");
    bc_print_str_ln("IF YOU CAN GET THE PART I WILL GIVE IT TO YOU.");
    bc_print_str_ln("THE SAME WILL HAPPEN ON MY TURN.");
    bc_print_str_ln("IF THERE IS A CHANGE IN EITHER BUG I WILL GIVE YOU THE");
    bc_print_str_ln("OPTION OF SEEING THE PICTURES OF THE BUGS.");
    bc_print_str_ln("THE NUMBERS STAND FOR PARTS AS FOLLOWS:");
    bc_print_str("NUMBER"); bc_print_str("\t"); bc_print_str("PART"); bc_print_str("\t"); bc_print_str_ln("NUMBER OF PART NEEDED");
    bc_print_str("1"); bc_print_str("\t"); bc_print_str("BODY"); bc_print_str("\t"); bc_print_str_ln("1");
    bc_print_str("2"); bc_print_str("\t"); bc_print_str("NECK"); bc_print_str("\t"); bc_print_str_ln("1");
    bc_print_str("3"); bc_print_str("\t"); bc_print_str("HEAD"); bc_print_str("\t"); bc_print_str_ln("1");
    bc_print_str("4"); bc_print_str("\t"); bc_print_str("FEELERS"); bc_print_str("\t"); bc_print_str_ln("2");
    bc_print_str("5"); bc_print_str("\t"); bc_print_str("TAIL"); bc_print_str("\t"); bc_print_str_ln("1");
    bc_print_str("6"); bc_print_str("\t"); bc_print_str("LEGS"); bc_print_str("\t"); bc_print_str_ln("6");
    bc_print_ln();
    bc_print_ln();

line_300:
    /* Line 300: Check for game over */
    if (y > 0) goto line_2480_exit;

    /* Line 310-330: Roll for player */
    z_roll = bc_int(6 * bc_rnd() + 1);
    c = 1;
    bc_print_str("YOU ROLLED A");
    bc_print_num_ln(z_roll);

    /* Line 340: ON Z GOTO */
    switch (z_roll) {
        case 1: goto line_350;
        case 2: goto line_430;
        case 3: goto line_540;
        case 4: goto line_650;
        case 5: goto line_760;
        case 6: goto line_870;
    }

line_350:
    /* Line 350-420: Body */
    bc_print_str_ln("1=BODY");
    if (b == 1) goto line_410;
    bc_print_str_ln("YOU NOW HAVE A BODY.");
    b = 1;
    c = 0;
    goto line_970;
line_410:
    bc_print_str_ln("YOU DO NOT NEED A BODY.");
    goto line_970;

line_430:
    /* Line 430-530: Neck */
    bc_print_str_ln("2=NECK");
    if (n == 1) goto line_500;
    if (b == 0) goto line_520;
    bc_print_str_ln("YOU NOW HAVE A NECK.");
    n = 1;
    c = 0;
    goto line_970;
line_500:
    bc_print_str_ln("YOU DO NOT NEED A NECK.");
    goto line_970;
line_520:
    bc_print_str_ln("YOU DO NOT HAVE A BODY.");
    goto line_970;

line_540:
    /* Line 540-640: Head */
    bc_print_str_ln("3=HEAD");
    if (n == 0) goto line_610;
    if (h == 1) goto line_630;
    bc_print_str_ln("YOU NEEDED A HEAD.");
    h = 1;
    c = 0;
    goto line_970;
line_610:
    bc_print_str_ln("YOU DO NOT HAVE A NECK.");
    goto line_970;
line_630:
    bc_print_str_ln("YOU HAVE A HEAD.");
    goto line_970;

line_650:
    /* Line 650-750: Feelers */
    bc_print_str_ln("4=FEELERS");
    if (h == 0) goto line_740;
    if (a == 2) goto line_720;
    bc_print_str_ln("I NOW GIVE YOU A FEELER.");
    a = a + 1;
    c = 0;
    goto line_970;
line_720:
    bc_print_str_ln("YOU HAVE TWO FEELERS ALREADY.");
    goto line_970;
line_740:
    bc_print_str_ln("YOU DO NOT HAVE A HEAD.");
    goto line_970;

line_760:
    /* Line 760-860: Tail */
    bc_print_str_ln("5=TAIL");
    if (b == 0) goto line_830;
    if (t == 1) goto line_850;
    bc_print_str_ln("I NOW GIVE YOU A TAIL.");
    t = t + 1;
    c = 0;
    goto line_970;
line_830:
    bc_print_str_ln("YOU DO NOT HAVE A BODY.");
    goto line_970;
line_850:
    bc_print_str_ln("YOU ALREADY HAVE A TAIL.");
    goto line_970;

line_870:
    /* Line 870-960: Legs */
    bc_print_str_ln("6=LEG");
    if (l == 6) goto line_940;
    if (b == 0) goto line_960;
    l = l + 1;
    c = 0;
    bc_print_str("YOU NOW HAVE");
    bc_print_num(l);
    bc_print_str_ln("LEGS.");
    goto line_970;
line_940:
    bc_print_str_ln("YOU HAVE 6 FEET ALREADY.");
    goto line_970;
line_960:
    bc_print_str_ln("YOU DO NOT HAVE A BODY.");

line_970:
    /* Line 970-980: Computer's turn */
    x_roll = bc_int(6 * bc_rnd() + 1);
    bc_print_ln();
    /* Line 975: DELAY loop - we skip this in C */
    bc_print_str("I ROLLED A");
    bc_print_num_ln(x_roll);

    /* Line 990: ON X GOTO */
    switch (x_roll) {
        case 1: goto line_1000;
        case 2: goto line_1080;
        case 3: goto line_1190;
        case 4: goto line_1300;
        case 5: goto line_1410;
        case 6: goto line_1520;
    }

line_1000:
    /* Computer body */
    bc_print_str_ln("1=BODY");
    if (p == 1) goto line_1060;
    bc_print_str_ln("I NOW HAVE A BODY.");
    c = 0;
    p = 1;
    goto line_1630;
line_1060:
    bc_print_str_ln("I DO NOT NEED A BODY.");
    goto line_1630;

line_1080:
    /* Computer neck */
    bc_print_str_ln("2=NECK");
    if (q == 1) goto line_1150;
    if (p == 0) goto line_1170;
    bc_print_str_ln("I NOW HAVE A NECK.");
    q = 1;
    c = 0;
    goto line_1630;
line_1150:
    bc_print_str_ln("I DO NOT NEED A NECK.");
    goto line_1630;
line_1170:
    bc_print_str_ln("I DO NOT HAVE A BODY.");
    goto line_1630;

line_1190:
    /* Computer head */
    bc_print_str_ln("3=HEAD");
    if (q == 0) goto line_1260;
    if (r == 1) goto line_1280;
    bc_print_str_ln("I NEEDED A HEAD.");
    r = 1;
    c = 0;
    goto line_1630;
line_1260:
    bc_print_str_ln("I DO NOT HAVE A NECK.");
    goto line_1630;
line_1280:
    bc_print_str_ln("I DO NOT NEED A HEAD.");
    goto line_1630;

line_1300:
    /* Computer feelers */
    bc_print_str_ln("4=FEELERS");
    if (r == 0) goto line_1390;
    if (s == 2) goto line_1370;
    bc_print_str_ln("I GET A FEELER.");
    s = s + 1;
    c = 0;
    goto line_1630;
line_1370:
    bc_print_str_ln("I HAVE 2 FEELERS ALREADY.");
    goto line_1630;
line_1390:
    bc_print_str_ln("I DO NOT HAVE A HEAD.");
    goto line_1630;

line_1410:
    /* Computer tail */
    bc_print_str_ln("5=TAIL");
    if (p == 0) goto line_1480;
    if (u == 1) goto line_1500;
    bc_print_str_ln("I NOW HAVE A TAIL.");
    u = 1;
    c = 0;
    goto line_1630;
line_1480:
    bc_print_str_ln("I DO NOT HAVE A BODY.");
    goto line_1630;
line_1500:
    bc_print_str_ln("I DO NOT NEED A TAIL.");
    goto line_1630;

line_1520:
    /* Computer legs */
    bc_print_str_ln("6=LEGS");
    if (v == 6) goto line_1590;
    if (p == 0) goto line_1610;
    v = v + 1;
    c = 0;
    bc_print_str("I NOW HAVE");
    bc_print_num(v);
    bc_print_str_ln("LEGS.");
    goto line_1630;
line_1590:
    /* Note: Original uses PRINT, (comma) which goes to next zone */
    bc_print_str("\t");
    bc_print_str_ln("I HAVE 6 FEET.");
    goto line_1630;
line_1610:
    bc_print_str_ln("I DO NOT HAVE A BODY.");

line_1630:
    /* Line 1630-1640: Check if player won */
    if (a == 2 && t == 1 && l == 6) {
        bc_print_str_ln("YOUR BUG IS FINISHED.");
        y = y + 1;
    }

    /* Line 1670-1700: Check if computer won */
    if (s == 2 && p == 1 && v == 6) {
        bc_print_str_ln("MY BUG IS FINISHED.");
        y = y + 2;
    }

    /* Line 1710: If no change, skip pictures */
    if (c == 1) goto line_300;

    /* Line 1720-1740: Ask if want pictures */
    bc_print_str("DO YOU WANT THE PICTURES");
    strcpy(z_str, bc_input_str_default());
    if (strcmp(z_str, "NO") == 0) goto line_300;

    /* Print the bugs */
    print_bugs();

    /* Line 2450-2460: Check game over or continue */
    if (y != 0) goto line_2540;
    goto line_300;

line_2480_exit:
    /* This handles the case where y>0 at start of loop */
    /* Fall through to end message */

line_2540:
    bc_print_str_ln("I HOPE YOU ENJOYED THE GAME, PLAY IT AGAIN SOON!!");

    basic_compat_cleanup();
}

/*
 * RND test mode - outputs N random numbers for comparison testing.
 * Run with: ./bug --rnd-test <count>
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
