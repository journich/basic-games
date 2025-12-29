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

static int P[5][3];  /* Mugwump positions (1-indexed) */

static void hide_mugwumps(void) {
    for (int J = 1; J <= 2; J++) {
        for (int I = 1; I <= 4; I++) {
            P[I][J] = bc_int(10 * bc_rnd());
        }
    }
}

static void run_game(void) {
    int T, M, N, I, J;
    double D;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 1-3: Title */
    bc_tab(33); bc_print_str_ln("MUGWUMP");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 20-100: Instructions */
    bc_print_str_ln("THE OBJECT OF THIS GAME IS TO FIND FOUR MUGWUMPS");
    bc_print_str_ln("HIDDEN ON A 10 BY 10 GRID.  HOMEBASE IS POSITION 0,0.");
    bc_print_str_ln("ANY GUESS YOU MAKE MUST BE TWO NUMBERS WITH EACH");
    bc_print_str_ln("NUMBER BETWEEN 0 AND 9, INCLUSIVE.  FIRST NUMBER");
    bc_print_str_ln("IS DISTANCE TO RIGHT OF HOMEBASE AND SECOND NUMBER");
    bc_print_str_ln("IS DISTANCE ABOVE HOMEBASE.");
    bc_print_ln();
    bc_print_str_ln("YOU GET 10 TRIES.  AFTER EACH TRY, I WILL TELL");
    bc_print_str_ln("YOU HOW FAR YOU ARE FROM EACH MUGWUMP.");
    bc_print_ln();

line_240:
    hide_mugwumps();
    T = 0;

line_260:
    T = T + 1;
    bc_print_ln();
    bc_print_ln();
    bc_print_str("TURN NO.");
    bc_print_num_semi(T);
    bc_print_str("-- WHAT IS YOUR GUESS");
    M = (int)bc_input_num_default();
    N = (int)bc_input_num_default();

    /* Check each mugwump */
    for (I = 1; I <= 4; I++) {
        if (P[I][1] == -1) continue;
        if (P[I][1] == M && P[I][2] == N) {
            P[I][1] = -1;
            bc_print_str("YOU HAVE FOUND MUGWUMP");
            bc_print_num_ln(I);
        } else {
            D = bc_sqr((P[I][1] - M) * (P[I][1] - M) + (P[I][2] - N) * (P[I][2] - N));
            bc_print_str("YOU ARE");
            bc_print_num_semi((double)bc_int(D * 10) / 10);
            bc_print_str("UNITS FROM MUGWUMP");
            bc_print_num_ln(I);
        }
    }

    /* Check if all found */
    for (J = 1; J <= 4; J++) {
        if (P[J][1] != -1) goto line_470;
    }
    bc_print_ln();
    bc_print_str("YOU GOT THEM ALL IN");
    bc_print_num_semi(T);
    bc_print_str_ln("TURNS!");
    goto line_580;

line_470:
    if (T < 10) goto line_260;

    /* Out of turns */
    bc_print_ln();
    bc_print_str_ln("SORRY, THAT'S 10 TRIES.  HERE IS WHERE THEY'RE HIDING:");
    for (I = 1; I <= 4; I++) {
        if (P[I][1] == -1) continue;
        bc_print_str("MUGWUMP");
        bc_print_num_semi(I);
        bc_print_str("IS AT (");
        bc_print_num_semi(P[I][1]);
        bc_print_str(",");
        bc_print_num_semi(P[I][2]);
        bc_print_str_ln(")");
    }

line_580:
    bc_print_ln();
    bc_print_str_ln("THAT WAS FUN! LET'S PLAY AGAIN.......");
    bc_print_str_ln("FOUR MORE MUGWUMPS ARE NOW IN HIDING.");
    goto line_240;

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
