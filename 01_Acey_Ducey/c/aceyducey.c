/*
 * Acey Ducey - C17 Port
 * Original BASIC by Bill Palmby of Prairie View, Illinois
 * From "BASIC Computer Games" by David Ahl (1978)
 *
 * This is a faithful port that produces identical output to the original
 * BASIC program, including all bugs and quirks:
 *
 * - Variable N=100 is assigned but never used (line 100)
 * - Extra blank line printed only when card B is an Ace (line 640)
 * - "ACE" for card C has a leading space (line 890)
 * - Extra blank line printed only when card C is an Ace (line 900)
 * - Redundant range checks on card values
 *
 * The game: Two cards are dealt. Bet on whether a third card's value
 * will fall between the first two. Cards are 2-14 (Jack=11, Queen=12,
 * King=13, Ace=14).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "basic_compat.h"

/*
 * Print a card value (2-14) as number or face card name.
 * Note: ACE printing differs between cards - see print_card_c()
 */
static void print_card_a(int card) {
    /* Lines 350-480: Print card A */
    if (card < 11) {
        bc_print_num_ln(card);          /* Line 400: PRINT A */
    } else if (card == 11) {
        bc_print_str_ln("JACK");        /* Line 420 */
    } else if (card == 12) {
        bc_print_str_ln("QUEEN");       /* Line 440 */
    } else if (card == 13) {
        bc_print_str_ln("KING");        /* Line 460 */
    } else {
        bc_print_str_ln("ACE");         /* Line 480 */
    }
}

static void print_card_b(int card) {
    /* Lines 500-640: Print card B */
    if (card < 11) {
        bc_print_num_ln(card);          /* Line 550: PRINT B */
    } else if (card == 11) {
        bc_print_str_ln("JACK");        /* Line 570 */
    } else if (card == 12) {
        bc_print_str_ln("QUEEN");       /* Line 590 */
    } else if (card == 13) {
        bc_print_str_ln("KING");        /* Line 610 */
    } else {
        bc_print_str_ln("ACE");         /* Line 630 */
        bc_print_ln();                  /* Line 640: Extra PRINT only for ACE! (bug) */
    }
}

static void print_card_c(int card) {
    /* Lines 760-900: Print card C */
    if (card < 11) {
        bc_print_num_ln(card);          /* Line 810: PRINT C */
    } else if (card == 11) {
        bc_print_str_ln("JACK");        /* Line 830 */
    } else if (card == 12) {
        bc_print_str_ln("QUEEN");       /* Line 850 */
    } else if (card == 13) {
        bc_print_str_ln("KING");        /* Line 870 */
    } else {
        /* Line 890: PRINT "ACE" - note the leading space in original! */
        bc_print_str_ln(" ACE");
        bc_print_ln();                  /* Line 900: Extra PRINT only for ACE! (bug) */
    }
}

/*
 * Generate a random card value 2-14.
 * Mimics: INT(14*RND(1))+2 with redundant range checks.
 *
 * The range checks at lines 280-290, 310-320, 740-750 are actually
 * redundant since INT(14*RND(1))+2 produces 2-15, and only 15 would
 * fail the >14 check. We preserve this behavior exactly.
 */
static int deal_card(void) {
    int card;
    do {
        /* Line 270/300/730: A=INT(14*RND(1))+2 */
        card = bc_int(14 * bc_rnd()) + 2;
        /* Lines 280-290/310-320/740-750: Redundant range checks */
    } while (card < 2 || card > 14);
    return card;
}

/*
 * Deal two cards ensuring first < second.
 * Mimics lines 260-330.
 */
static void deal_two_cards(int *a, int *b) {
    do {
        *a = deal_card();   /* Lines 270-290 */
        *b = deal_card();   /* Lines 300-320 */
    } while (*a >= *b);     /* Line 330: IF A>=B THEN 270 */
}

static void run_game(void) {
    int n;          /* Line 100: N=100 (unused - preserving bug) */
    int q;          /* Player's money */
    int a, b, c;    /* Cards */
    int m;          /* Bet amount */
    char input_str[256];

    /* Initialize compatibility layer */
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-80: Title and instructions */
    bc_tab(26);
    bc_print_str_ln("ACEY DUCEY CARD GAME");                    /* Line 10 */
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY"); /* Line 20 */
    bc_print_ln();                                               /* Line 21 */
    bc_print_ln();                                               /* Line 22 */
    bc_print_str_ln("ACEY-DUCEY IS PLAYED IN THE FOLLOWING MANNER "); /* Line 30 */
    bc_print_str_ln("THE DEALER (COMPUTER) DEALS TWO CARDS FACE UP");  /* Line 40 */
    bc_print_str_ln("YOU HAVE AN OPTION TO BET OR NOT BET DEPENDING"); /* Line 50 */
    bc_print_str_ln("ON WHETHER OR NOT YOU FEEL THE CARD WILL HAVE");  /* Line 60 */
    bc_print_str_ln("A VALUE BETWEEN THE FIRST TWO.");                 /* Line 70 */
    bc_print_str_ln("IF YOU DO NOT WANT TO BET, INPUT A 0");           /* Line 80 */

    /* Line 100-110: Initialize money */
    n = 100;        /* Line 100: N=100 (never used - bug preserved) */

line_110:
    q = 100;        /* Line 110: Q=100 */

line_120:
    /* Line 120: PRINT "YOU NOW HAVE ";Q;" DOLLARS." */
    bc_print_str("YOU NOW HAVE ");
    bc_print_num_semi(q);
    bc_print_str_ln(" DOLLARS.");
    bc_print_ln();  /* Line 130 */
    /* Line 140: GOTO 260 - fall through to line_260 */

line_260:
    bc_print_str_ln("HERE ARE YOUR NEXT TWO CARDS: ");  /* Line 260 */

    /* Lines 270-330: Deal two cards with A < B */
    deal_two_cards(&a, &b);

    /* Lines 350-480: Print card A */
    print_card_a(a);

    /* Lines 500-640: Print card B */
    print_card_b(b);

line_650:
    bc_print_ln();  /* Line 650 */

    /* Line 660: INPUT"WHAT IS YOUR BET";M */
    m = (int)bc_input_num("WHAT IS YOUR BET");

    /* Lines 670-677: Check for chicken (bet = 0) */
    if (m == 0) {
        bc_print_str_ln("CHICKEN!!");   /* Line 675 */
        bc_print_ln();                  /* Line 676 */
        goto line_260;                  /* Line 677 */
    }

    /* Lines 680-710: Check for betting too much */
    if (m > q) {
        bc_print_str_ln("SORRY, MY FRIEND, BUT YOU BET TOO MUCH.");  /* Line 690 */
        bc_print_str("YOU HAVE ONLY ");
        bc_print_num_semi(q);
        bc_print_str_ln(" DOLLARS TO BET.");  /* Line 700 */
        goto line_650;                        /* Line 710 */
    }

    /* Lines 730-750: Deal third card */
    c = deal_card();

    /* Lines 760-900: Print card C */
    print_card_c(c);

    /* Lines 910-970: Check win/lose condition */
    if (c > a) {                /* Line 910: IF C>A THEN 930 */
        if (c >= b) {           /* Line 930: IF C>=B THEN 970 (lose) */
            goto line_970;
        }
        /* Win! A < C < B */
        bc_print_str_ln("YOU WIN!!!");  /* Line 950 */
        q = q + m;                      /* Line 210: Q=Q+M */
        goto line_120;                  /* Line 220: GOTO 120 */
    }

line_970:
    bc_print_str_ln("SORRY, YOU LOSE");     /* Line 970 */

    /* Line 980: IF M<Q THEN 240 */
    if (m < q) {
        q = q - m;              /* Line 240: Q=Q-M */
        goto line_120;          /* Line 250: GOTO 120 */
    }

    /* Lines 990-1040: Player lost everything */
    bc_print_ln();              /* Line 990 */
    bc_print_ln();              /* Line 1000 */
    bc_print_str_ln("SORRY, FRIEND, BUT YOU BLEW YOUR WAD.");  /* Line 1010 */
    bc_print_ln();              /* Line 1015: PRINT */
    bc_print_ln();              /* Line 1015: PRINT (second one) */

    /* Line 1020: INPUT"TRY AGAIN (YES OR NO)";A$ */
    strcpy(input_str, bc_input_str("TRY AGAIN (YES OR NO)"));

    bc_print_ln();              /* Line 1025: PRINT */
    bc_print_ln();              /* Line 1025: PRINT (second one) */

    /* Line 1030: IF A$="YES" THEN 110 */
    if (strcmp(input_str, "YES") == 0) {
        goto line_110;
    }

    /* Line 1040: PRINT"O.K., HOPE YOU HAD FUN!" */
    bc_print_str_ln("O.K., HOPE YOU HAD FUN!");

    /* Line 1050: END */
    basic_compat_cleanup();
}

/*
 * RND test mode - outputs N random numbers for comparison testing.
 * Run with: ./aceyducey --rnd-test <count>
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
