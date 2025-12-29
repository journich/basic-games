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

static double Y1, M1, T, M, Y, R;
static int C, A1;

static void run_game(void) {
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Title */
    bc_tab(31); bc_print_str_ln("EVEN WINS");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln();

    Y1 = 0;
    M1 = 0;

    bc_print_str_ln("     THIS IS A TWO PERSON GAME CALLED 'EVEN WINS.'");
    bc_print_str_ln("TO PLAY THE GAME, THE PLAYERS NEED 27 MARBLES OR");
    bc_print_str_ln("OTHER OBJECTS ON A TABLE.");
    bc_print_ln(); bc_print_ln();
    bc_print_str_ln("     THE 2 PLAYERS ALTERNATE TURNS, WITH EACH PLAYER");
    bc_print_str_ln("REMOVING FROM 1 TO 4 MARBLES ON EACH MOVE.  THE GAME");
    bc_print_str_ln("ENDS WHEN THERE ARE NO MARBLES LEFT, AND THE WINNER");
    bc_print_str_ln("IS THE ONE WITH AN EVEN NUMBER OF MARBLES.");
    bc_print_ln(); bc_print_ln();
    bc_print_str_ln("     THE ONLY RULES ARE THAT (1) YOU MUST ALTERNATE TURNS,");
    bc_print_str_ln("(2) YOU MUST TAKE BETWEEN 1 AND 4 MARBLES EACH TURN,");
    bc_print_str_ln("AND (3) YOU CANNOT SKIP A TURN.");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

line_200:
    bc_print_str_ln("     TYPE A '1' IF YOU WANT TO GO FIRST, AND TYPE");
    bc_print_str_ln("A '0' IF YOU WANT ME TO GO FIRST.");
    bc_print_str("? ");
    C = (int)bc_input_num_default();
    bc_print_ln();
    if (C == 0) goto line_250;
    goto line_1060;

line_250:
    T = 27;
    M = 2;

line_270:
    bc_print_ln();
    bc_print_str("TOTAL=");
    bc_print_num_ln(T);
    bc_print_ln();
    M1 = M1 + M;
    T = T - M;

line_300:
    bc_print_str("I PICK UP");
    bc_print_num_semi(M);
    bc_print_str_ln("MARBLES.");
    if (T == 0) goto line_880;
    bc_print_ln();
    bc_print_str("TOTAL=");
    bc_print_num_ln(T);
    bc_print_ln();

line_340:
    bc_print_str("     AND WHAT IS YOUR NEXT MOVE, MY TOTAL IS");
    bc_print_num_ln(M1);

line_350:
    bc_print_str("? ");
    Y = bc_input_num_default();
    bc_print_ln();

line_360:
    if (Y < 1) goto line_1160;
    if (Y > 4) goto line_1160;
    if (Y <= T) goto line_430;
    bc_print_str_ln("     YOU HAVE TRIED TO TAKE MORE MARBLES THAN THERE ARE");
    bc_print_str_ln("LEFT.  TRY AGAIN.");
    goto line_350;

line_430:
    Y1 = Y1 + Y;
    T = T - Y;
    if (T == 0) goto line_880;
    bc_print_str("TOTAL=");
    bc_print_num_ln(T);
    bc_print_ln();
    bc_print_str("YOUR TOTAL IS");
    bc_print_num_ln(Y1);
    if (T < 0.5) goto line_880;
    R = T - 6 * bc_int(T / 6);
    if (bc_int(Y1 / 2) == Y1 / 2) goto line_700;
    if (T < 4.2) goto line_580;
    if (R > 3.4) goto line_620;
    M = R + 1;
    M1 = M1 + M;
    T = T - M;
    goto line_300;

line_580:
    M = T;
    T = T - M;
    goto line_830;

line_620:
    if (R < 4.7) goto line_660;
    if (R > 3.5) goto line_660;
    M = 1;
    goto line_670;

line_660:
    M = 4;

line_670:
    T = T - M;
    M1 = M1 + M;
    goto line_300;

line_700:
    if (R < 1.5) goto line_1020;
    if (R > 5.3) goto line_1020;
    M = R - 1;
    M1 = M1 + M;
    T = T - M;
    if (T < 0.2) goto line_790;
    goto line_300;

line_790:
    bc_print_str("I PICK UP");
    bc_print_num_semi(M);
    bc_print_str_ln("MARBLES.");
    bc_print_ln();
    goto line_880;

line_830:
    bc_print_str("I PICK UP");
    bc_print_num_semi(M);
    bc_print_str_ln("MARBLES.");
    bc_print_ln();
    bc_print_str_ln("TOTAL = 0");
    M1 = M1 + M;

line_880:
    bc_print_str_ln("THAT IS ALL OF THE MARBLES.");
    bc_print_ln();
    bc_print_str(" MY TOTAL IS");
    bc_print_num_semi(M1);
    bc_print_str(", YOUR TOTAL IS");
    bc_print_num_ln(Y1);
    bc_print_ln();
    if (bc_int(M1 / 2) == M1 / 2) goto line_950;
    bc_print_str_ln("     YOU WON.  DO YOU WANT TO PLAY");
    goto line_960;

line_950:
    bc_print_str_ln("     I WON.  DO YOU WANT TO PLAY");

line_960:
    bc_print_str_ln("AGAIN?  TYPE 1 FOR YES AND 0 FOR NO.");
    bc_print_str("? ");
    A1 = (int)bc_input_num_default();
    if (A1 == 0) goto line_1030;
    M1 = 0;
    Y1 = 0;
    goto line_200;

line_1020:
    goto line_660;

line_1030:
    bc_print_ln();
    bc_print_str_ln("OK.  SEE YOU LATER.");
    goto line_1230;

line_1060:
    T = 27;
    bc_print_ln(); bc_print_ln(); bc_print_ln();
    bc_print_str("TOTAL=");
    bc_print_num_ln(T);
    bc_print_ln(); bc_print_ln();
    bc_print_str("WHAT IS YOUR FIRST MOVE? ");
    Y = bc_input_num_default();
    goto line_360;

line_1160:
    bc_print_ln();
    bc_print_str_ln("THE NUMBER OF MARBLES YOU TAKE MUST BE A POSITIVE");
    bc_print_str_ln("INTEGER BETWEEN 1 AND 4.");
    bc_print_ln();
    bc_print_str_ln("     WHAT IS YOUR NEXT MOVE?");
    bc_print_ln();
    goto line_350;

line_1230:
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
