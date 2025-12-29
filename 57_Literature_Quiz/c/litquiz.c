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
    int r;       /* Score counter */
    double a;    /* Answer input */

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 1-3: Title */
    bc_tab(25); bc_print_str_ln("LITERATURE QUIZ");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 5: Initialize score */
    r = 0;

    /* Line 10-15: Instructions */
    bc_print_str_ln("TEST YOUR KNOWLEDGE OF CHILDREN'S LITERATURE.");
    bc_print_ln();
    bc_print_str_ln("THIS IS A MULTIPLE-CHOICE QUIZ.");
    bc_print_str_ln("TYPE A 1, 2, 3, OR 4 AFTER THE QUESTION MARK.");
    bc_print_ln();
    bc_print_str_ln("GOOD LUCK!");
    bc_print_ln();
    bc_print_ln();

    /* Line 40-47: Question 1 - Pinocchio */
    bc_print_str_ln("IN PINOCCHIO, WHAT WAS THE NAME OF THE CAT");
    bc_print_str("1)TIGGER, 2)CICERO, 3)FIGARO, 4)GUIPETTO");
    a = bc_input_num_default();
    if (bc_int(a) == 3) {
        bc_print_str_ln("VERY GOOD!  HERE'S ANOTHER.");
        r = r + 1;
    } else {
        bc_print_str_ln("SORRY...FIGARO WAS HIS NAME.");
    }

    /* Line 50-57: Question 2 - Bugs Bunny */
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("FROM WHOSE GARDEN DID BUGS BUNNY STEAL THE CARROTS?");
    bc_print_str("1)MR. NIXON'S, 2)ELMER FUDD'S, 3)CLEM JUDD'S, 4)STROMBOLI'S");
    a = bc_input_num_default();
    if (bc_int(a) == 2) {
        bc_print_str_ln("PRETTY GOOD!");
        r = r + 1;
    } else {
        bc_print_str_ln("TOO BAD...IT WAS ELMER FUDD'S GARDEN.");
    }

    /* Line 60-67: Question 3 - Wizard of Oz */
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("IN THE WIZARD OF OS, DOROTHY'S DOG WAS NAMED");
    bc_print_str("1)CICERO, 2)TRIXIA, 3)KING, 4)TOTO");
    a = bc_input_num_default();
    if (bc_int(a) == 4) {
        bc_print_str_ln("YEA!  YOU'RE A REAL LITERATURE GIANT.");
        r = r + 1;
    } else {
        bc_print_str_ln("BACK TO THE BOOKS,...TOTO WAS HIS NAME.");
    }

    /* Line 70-77: Question 4 - Snow White */
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("WHO WAS THE FAIR MAIDEN WHO ATE THE POISON APPLE");
    bc_print_str("1)SLEEPING BEAUTY, 2)CINDERELLA, 3)SNOW WHITE, 4)WENDY");
    a = bc_input_num_default();
    if (bc_int(a) == 3) {
        bc_print_str_ln("GOOD MEMORY!");
        r = r + 1;
    } else {
        bc_print_str_ln("OH, COME ON NOW...IT WAS SNOW WHITE.");
    }

    /* Line 80-130: Evaluate final score */
    bc_print_ln();
    bc_print_ln();

    if (r == 4) {
        /* Line 100-130: Perfect score */
        bc_print_str_ln("WOW!  THAT'S SUPER!  YOU REALLY KNOW YOUR NURSERY");
        bc_print_str_ln("YOUR NEXT QUIZ WILL BE ON 2ND CENTURY CHINESE");
        bc_print_str_ln("LITERATURE (HA, HA, HA)");
        goto line_999;
    }

    if (r < 2) {
        /* Line 200-205: Poor score */
        bc_print_str_ln("UGH.  THAT WAS DEFINITELY NOT TOO SWIFT.  BACK TO");
        bc_print_str_ln("NURSERY SCHOOL FOR YOU, MY FRIEND.");
        goto line_999;
    }

    /* Line 92-94: Medium score */
    bc_print_str_ln("NOT BAD, BUT YOU MIGHT SPEND A LITTLE MORE TIME");
    bc_print_str_ln("READING THE NURSERY GREATS.");

line_999:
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
