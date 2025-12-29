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

static double A, B, C, D, E, F;
static int X, Y, G, T;

static void run_game(void) {
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Title */
    bc_tab(33); bc_print_str_ln("COMBAT");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    bc_print_str_ln("I AM AT WAR WITH YOU.");
    bc_print_str_ln("WE HAVE 72000 SOLDIERS APIECE.");

line_5:
    bc_print_ln();
    bc_print_str_ln("DISTRIBUTE YOUR FORCES.");
    bc_print_str("\t\tME\t  YOU\n");

    bc_print_str("ARMY\t\t30000\t? ");
    A = bc_input_num_default();

    bc_print_str("NAVY\t\t20000\t? ");
    B = bc_input_num_default();

    bc_print_str("A. F.\t\t22000\t? ");
    C = bc_input_num_default();

    if (A + B + C > 72000) goto line_5;

    D = 30000;
    E = 20000;
    F = 22000;

    bc_print_str_ln("YOU ATTACK FIRST. TYPE (1) FOR ARMY; (2) FOR NAVY;");
    bc_print_str_ln("AND (3) FOR AIR FORCE.");

line_19:
    bc_print_str("? ");
    Y = (int)bc_input_num_default();

line_20:
    bc_print_str("HOW MANY MEN? ");
    X = (int)bc_input_num_default();
    if (X < 0) goto line_20;

    switch (Y) {
        case 1: goto line_100;
        case 2: goto line_200;
        case 3: goto line_300;
        default: goto line_19;
    }

line_100:
    if (X > A) goto line_20;
    if (X < A / 3) goto line_120;
    if (X < 2 * A / 3) goto line_150;
    goto line_270;

line_120:
    bc_print_str("YOU LOST");
    bc_print_num_semi(X);
    bc_print_str_ln("MEN FROM YOUR ARMY.");
    A = bc_int(A - X);
    goto line_500;

line_150:
    bc_print_str("YOU LOST");
    bc_print_num_semi(bc_int(X / 3));
    bc_print_str("MEN, BUT I LOST ");
    bc_print_num_ln(bc_int(2 * D / 3));
    A = bc_int(A - X / 3);
    D = 0;
    goto line_500;

line_200:
    if (X > B) goto line_20;
    if (X < E / 3) goto line_230;
    if (X < 2 * E / 3) goto line_250;
    goto line_270;

line_230:
    bc_print_str_ln("YOUR ATTACK WAS STOPPED!");
    B = bc_int(B - X);
    goto line_500;

line_250:
    bc_print_str("YOU DESTROYED");
    bc_print_num_semi(bc_int(2 * E / 3));
    bc_print_str_ln("OF MY ARMY.");
    E = bc_int(E / 3);
    goto line_500;

line_270:
    bc_print_str_ln("YOU SUNK ONE OF MY PATROL BOATS, BUT I WIPED OUT TWO");
    bc_print_str_ln("OF YOUR AIR FORCE BASES AND 3 ARMY BASES.");
    A = bc_int(A / 3);
    C = bc_int(C / 3);
    E = bc_int(2 * E / 3);
    goto line_500;

line_300:
    if (X > C) goto line_20;
    if (X < C / 3) goto line_350;
    if (X < 2 * C / 3) goto line_370;
    goto line_380;

line_350:
    bc_print_str_ln("YOUR ATTACK WAS WIPED OUT.");
    C = bc_int(C - X);
    goto line_500;

line_370:
    bc_print_str_ln("WE HAD A DOGFIGHT. YOU WON - AND FINISHED YOUR MISSION.");
    D = bc_int(2 * D / 3);
    E = bc_int(E / 3);
    F = bc_int(F / 3);
    goto line_500;

line_380:
    bc_print_str_ln("YOU WIPED OUT ONE OF MY ARMY PATROLS, BUT I DESTROYED");
    bc_print_str_ln("TWO NAVY BASES AND BOMBED THREE ARMY BASES.");
    A = bc_int(A / 4);
    B = bc_int(B / 3);
    D = bc_int(2 * D / 3);

line_500:
    bc_print_ln();
    bc_print_str("\t\tYOU\tME\n");
    bc_print_str("ARMY\t\t");
    bc_print_num_semi(A);
    bc_print_str("\t");
    bc_print_num_ln(D);
    bc_print_str("NAVY\t\t");
    bc_print_num_semi(B);
    bc_print_str("\t");
    bc_print_num_ln(E);
    bc_print_str("A. F.\t\t");
    bc_print_num_semi(C);
    bc_print_str("\t");
    bc_print_num_ln(F);

line_1000:
    bc_print_str_ln("WHAT IS YOUR NEXT MOVE?");
    bc_print_str_ln("ARMY=1  NAVY=2  AIR FORCE=3");
    bc_print_str("? ");
    G = (int)bc_input_num_default();

line_1030:
    bc_print_str("HOW MANY MEN? ");
    T = (int)bc_input_num_default();
    if (T < 0) goto line_1030;

    switch (G) {
        case 1: goto line_1600;
        case 2: goto line_1700;
        case 3: goto line_1800;
        default: goto line_1000;
    }

line_1600:
    if (T > A) goto line_1030;
    if (T < D / 2) goto line_1630;
    bc_print_str_ln("YOU DESTROYED MY ARMY!");
    D = 0;
    goto line_2000;

line_1630:
    bc_print_str_ln("I WIPED OUT YOUR ATTACK!");
    A = A - T;
    goto line_2000;

line_1700:
    if (T > B) goto line_1030;
    if (T < E / 2) goto line_1750;
    goto line_1770;

line_1750:
    bc_print_str_ln("I SUNK TWO OF YOUR BATTLESHIPS, AND MY AIR FORCE");
    bc_print_str_ln("WIPED OUT YOUR UNGAURDED CAPITOL.");
    A = A / 4;
    B = B / 2;
    goto line_2000;

line_1770:
    bc_print_str_ln("YOUR NAVY SHOT DOWN THREE OF MY XIII PLANES,");
    bc_print_str_ln("AND SUNK THREE BATTLESHIPS.");
    F = 2 * F / 3;
    E = E / 2;
    goto line_2000;

line_1800:
    if (T > C) goto line_1030;
    if (T > F / 2) goto line_1830;
    goto line_1850;

line_1830:
    bc_print_str_ln("MY NAVY AND AIR FORCE IN A COMBINED ATTACK LEFT");
    bc_print_str_ln("YOUR COUNTRY IN SHAMBLES.");
    A = A / 3;
    B = B / 3;
    C = C / 3;
    goto line_2000;

line_1850:
    bc_print_str_ln("ONE OF YOUR PLANES CRASHED INTO MY HOUSE. I AM DEAD.");
    bc_print_str_ln("MY COUNTRY FELL APART.");
    goto line_2010;

line_2000:
    bc_print_ln();
    bc_print_str_ln("FROM THE RESULTS OF BOTH OF YOUR ATTACKS,");

    if (A + B + C > 1.5 * (D + E + F)) goto line_2010;
    if (A + B + C < (2.0 / 3.0) * (D + E + F)) goto line_2015;

    bc_print_str_ln("THE TREATY OF PARIS CONCLUDED THAT WE TAKE OUR");
    bc_print_str_ln("RESPECTIVE COUNTRIES AND LIVE IN PEACE.");
    goto line_2020;

line_2010:
    bc_print_str_ln("YOU WON, OH! SHUCKS!!!!");
    goto line_2020;

line_2015:
    bc_print_str_ln("YOU LOST-I CONQUERED YOUR COUNTRY.  IT SERVES YOU");
    bc_print_str_ln("RIGHT FOR PLAYING THIS STUPID GAME!!!");

line_2020:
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
