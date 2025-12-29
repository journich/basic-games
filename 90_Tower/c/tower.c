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

static int T[8][4];

static void print_towers(void) {
    int K, J, Z, V;

    for (K = 1; K <= 7; K++) {
        Z = 10;
        for (J = 1; J <= 3; J++) {
            if (T[K][J] == 0) {
                bc_tab(Z);
                bc_print_str("*");
            } else {
                bc_tab(Z - T[K][J] / 2);
                for (V = 1; V <= T[K][J]; V++) {
                    bc_print_str("*");
                }
            }
            Z = Z + 21;
        }
        bc_print_ln();
    }
}

static void run_game(void) {
    int E, D, N, S, M, Q, R, C, X, Y, U, V, W;
    char a_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(33); bc_print_str_ln("TOWERS");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

line_90:
    bc_print_ln();

    /* Initialize */
    E = 0;
    for (D = 1; D <= 7; D++) {
        for (N = 1; N <= 3; N++) {
            T[D][N] = 0;
        }
    }

    bc_print_str_ln("TOWERS OF HANOI PUZZLE.");
    bc_print_ln();
    bc_print_str_ln("YOU MUST TRANSFER THE DISKS FROM THE LEFT TO THE RIGHT");
    bc_print_str_ln("TOWER, ONE AT A TIME, NEVER PUTTING A LARGER DISK ON A");
    bc_print_str_ln("SMALLER DISK.");
    bc_print_ln();

line_215:
    bc_print_str("HOW MANY DISKS DO YOU WANT TO MOVE (7 IS MAX)");
    S = (int)bc_input_num_default();
    bc_print_ln();
    M = 0;

    for (Q = 1; Q <= 7; Q++) {
        if (Q == S) goto line_350;
    }

    E = E + 1;
    if (E > 2) goto line_310;
    bc_print_str_ln("SORRY, BUT I CAN'T DO THAT JOB FOR YOU.");
    goto line_215;

line_310:
    bc_print_str_ln("ALL RIGHT, WISE GUY, IF YOU CAN'T PLAY THE GAME RIGHT, I'LL");
    bc_print_str_ln("JUST TAKE MY PUZZLE AND GO HOME.  SO LONG.");
    goto end_game;

line_350:
    bc_print_str_ln("IN THIS PROGRAM, WE SHALL REFER TO DISKS BY NUMERICAL CODE.");
    bc_print_str_ln("3 WILL REPRESENT THE SMALLEST DISK, 5 THE NEXT SIZE,");
    bc_print_str_ln("7 THE NEXT, AND SO ON, UP TO 15.  IF YOU DO THE PUZZLE WITH");
    bc_print_str_ln("2 DISKS, THEIR CODE NAMES WOULD BE 13 AND 15.  WITH 3 DISKS");
    bc_print_str_ln("THE CODE NAMES WOULD BE 11, 13 AND 15, ETC.  THE NEEDLES");
    bc_print_str_ln("ARE NUMBERED FROM LEFT TO RIGHT, 1 TO 3.  WE WILL");
    bc_print_str_ln("START WITH THE DISKS ON NEEDLE 1, AND ATTEMPT TO MOVE THEM");
    bc_print_str_ln("TO NEEDLE 3.");
    bc_print_ln();
    bc_print_str_ln("GOOD LUCK!");
    bc_print_ln();

    /* Setup initial disk positions */
    Y = 7;
    D = 15;
    for (X = S; X >= 1; X--) {
        T[Y][1] = D;
        D = D - 2;
        Y = Y - 1;
    }

    print_towers();

line_480:
    bc_print_str("WHICH DISK WOULD YOU LIKE TO MOVE");
    E = 0;

line_500:
    D = (int)bc_input_num_default();
    if ((D - 3) * (D - 5) * (D - 7) * (D - 9) * (D - 11) * (D - 13) * (D - 15) == 0)
        goto line_580;
    bc_print_str_ln("ILLEGAL ENTRY... YOU MAY ONLY TYPE 3,5,7,9,11,13, OR 15.");
    E = E + 1;
    if (E > 1) goto line_560;
    goto line_500;

line_560:
    bc_print_str_ln("STOP WASTING MY TIME.  GO BOTHER SOMEONE ELSE.");
    goto end_game;

line_580:
    /* Check if requested disk is below another */
    for (R = 1; R <= 7; R++) {
        for (C = 1; C <= 3; C++) {
            if (T[R][C] == D) goto line_640;
        }
    }

line_640:
    for (Q = R; Q >= 1; Q--) {
        if (T[Q][C] == 0) continue;
        if (T[Q][C] < D) goto line_680;
    }
    goto line_700;

line_680:
    bc_print_str_ln("THAT DISK IS BELOW ANOTHER ONE.  MAKE ANOTHER CHOICE.");
    goto line_480;

line_700:
    E = 0;

line_705:
    bc_print_str("PLACE DISK ON WHICH NEEDLE");
    N = (int)bc_input_num_default();
    if ((N - 1) * (N - 2) * (N - 3) == 0) goto line_800;
    E = E + 1;
    if (E > 1) goto line_780;
    bc_print_str_ln("I'LL ASSUME YOU HIT THE WRONG KEY THIS TIME.  BUT WATCH IT,");
    bc_print_str_ln("I ONLY ALLOW ONE MISTAKE.");
    goto line_705;

line_780:
    bc_print_str_ln("I TRIED TO WARN YOU, BUT YOU WOULDN'T LISTEN.");
    bc_print_str_ln("BYE BYE, BIG SHOT.");
    goto end_game;

line_800:
    for (R = 1; R <= 7; R++) {
        if (T[R][N] != 0) goto line_840;
    }
    goto line_880;

line_840:
    if (D < T[R][N]) goto line_880;
    bc_print_str_ln("YOU CAN'T PLACE A LARGER DISK ON TOP OF A SMALLER ONE,");
    bc_print_str_ln("IT MIGHT CRUSH IT!");
    bc_print_str("NOW THEN, ");
    goto line_480;

line_880:
    /* Find where the disk is */
    for (V = 1; V <= 7; V++) {
        for (W = 1; W <= 3; W++) {
            if (T[V][W] == D) goto line_930;
        }
    }

line_930:
    /* Find empty space on needle N */
    for (U = 1; U <= 7; U++) {
        if (T[U][N] != 0) goto line_970;
    }
    U = 7;
    goto line_980;

line_970:
    U = U - 1;

line_980:
    T[U][N] = T[V][W];
    T[V][W] = 0;

    print_towers();

    M = M + 1;

    /* Check if done */
    for (R = 1; R <= 7; R++) {
        for (C = 1; C <= 2; C++) {
            if (T[R][C] != 0) goto line_1090;
        }
    }
    goto line_1120;

line_1090:
    if (M <= 128) goto line_480;
    bc_print_str_ln("SORRY, BUT I HAVE ORDERS TO STOP IF YOU MAKE MORE THAN");
    bc_print_str_ln("128 MOVES.");
    goto end_game;

line_1120:
    {
        int optimal = 1;
        for (int i = 0; i < S; i++) optimal *= 2;
        optimal -= 1;
        if (M == optimal) {
            bc_print_ln();
            bc_print_str_ln("CONGRATULATIONS!!");
            bc_print_ln();
        }
    }

    bc_print_str("YOU HAVE PERFORMED THE TASK IN");
    bc_print_num_semi(M);
    bc_print_str_ln("MOVES.");
    bc_print_ln();

line_1150:
    bc_print_str("TRY AGAIN (YES OR NO)");
    strcpy(a_str, bc_input_str_default());
    if (strcmp(a_str, "NO") == 0) goto line_1390;
    if (strcmp(a_str, "YES") == 0) goto line_90;
    bc_print_ln();
    bc_print_str("'YES' OR 'NO' PLEASE");
    strcpy(a_str, bc_input_str_default());
    goto line_1150;

line_1390:
    bc_print_ln();
    bc_print_str_ln("THANKS FOR THE GAME!");
    bc_print_ln();

end_game:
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
