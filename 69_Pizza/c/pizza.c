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

static const char *STREETS[] = {"", "A", "B", "C", "D", "E", "F", "G", "H",
                                 "I", "J", "K", "L", "M", "N", "O", "P"};
static const char *ROWS[] = {"", "1", "2", "3", "4"};

static void run_game(void) {
    char n_str[256], a_str[256];
    int I, K, S1, S, T;
    double A[3];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 5-15: Title */
    bc_tab(33); bc_print_str_ln("PIZZA");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 30-100 */
    bc_print_str_ln("PIZZA DELIVERY GAME");
    bc_print_ln();
    bc_print_str("WHAT IS YOUR FIRST NAME");
    strcpy(n_str, bc_input_str_default());
    bc_print_ln();

    bc_print_str("HI, ");
    bc_print_str(n_str);
    bc_print_str_ln(".  IN THIS GAME YOU ARE TO TAKE ORDERS");
    bc_print_str_ln("FOR PIZZAS.  THEN YOU ARE TO TELL A DELIVERY BOY");
    bc_print_str_ln("WHERE TO DELIVER THE ORDERED PIZZAS.");
    bc_print_ln();
    bc_print_ln();

    /* Lines 230-440: Print map */
    bc_print_str_ln("MAP OF THE CITY OF HYATTSVILLE");
    bc_print_ln();
    bc_print_str_ln(" -----1-----2-----3-----4-----");

    K = 4;
    for (I = 1; I <= 4; I++) {
        bc_print_str_ln("-");
        bc_print_str_ln("-");
        bc_print_str_ln("-");
        bc_print_str_ln("-");

        bc_print_str(ROWS[K]);
        S1 = 16 - 4 * I + 1;
        bc_print_str("     ");
        bc_print_str(STREETS[S1]);
        bc_print_str("     ");
        bc_print_str(STREETS[S1 + 1]);
        bc_print_str("     ");
        bc_print_str(STREETS[S1 + 2]);
        bc_print_str("     ");
        bc_print_str(STREETS[S1 + 3]);
        bc_print_str("     ");
        bc_print_str_ln(ROWS[K]);

        K = K - 1;
    }

    bc_print_str_ln("-");
    bc_print_str_ln("-");
    bc_print_str_ln("-");
    bc_print_str_ln("-");
    bc_print_str_ln(" -----1-----2-----3-----4-----");
    bc_print_ln();

    /* Lines 460-520 */
    bc_print_str_ln("THE OUTPUT IS A MAP OF THE HOMES WHERE");
    bc_print_str_ln("YOU ARE TO SEND PIZZAS.");
    bc_print_ln();
    bc_print_str_ln("YOUR JOB IS TO GIVE A TRUCK DRIVER");
    bc_print_str_ln("THE LOCATION OR COORDINATES OF THE");
    bc_print_str_ln("HOME ORDERING THE PIZZA.");
    bc_print_ln();

line_520:
    bc_print_str("DO YOU NEED MORE DIRECTIONS");
    strcpy(a_str, bc_input_str_default());

    if (strcmp(a_str, "YES") == 0) goto line_590;
    if (strcmp(a_str, "NO") == 0) goto line_750;
    bc_print_str("'YES' OR 'NO' PLEASE, NOW THEN,");
    goto line_520;

line_590:
    bc_print_ln();
    bc_print_str_ln("SOMEBODY WILL ASK FOR A PIZZA TO BE");
    bc_print_str_ln("DELIVERED.  THEN A DELIVERY BOY WILL");
    bc_print_str_ln("ASK YOU FOR THE LOCATION.");
    bc_print_str_ln("     EXAMPLE:");
    bc_print_str_ln("THIS IS J.  PLEASE SEND A PIZZA.");
    bc_print_str("DRIVER TO ");
    bc_print_str(n_str);
    bc_print_str_ln(".  WHERE DOES J LIVE?");
    bc_print_str_ln("YOUR ANSWER WOULD BE 2,3");
    bc_print_ln();

    bc_print_str("UNDERSTAND");
    strcpy(a_str, bc_input_str_default());
    if (strcmp(a_str, "YES") == 0) goto line_690;
    bc_print_str_ln("THIS JOB IS DEFINITELY TOO DIFFICULT FOR YOU. THANKS ANYWAY");
    goto line_999;

line_690:
    bc_print_str_ln("GOOD.  YOU ARE NOW READY TO START TAKING ORDERS.");
    bc_print_ln();
    bc_print_str_ln("GOOD LUCK!!");
    bc_print_ln();

line_750:
    for (I = 1; I <= 5; I++) {
        S = bc_int(bc_rnd() * 16 + 1);
        bc_print_ln();
        bc_print_str("HELLO ");
        bc_print_str(n_str);
        bc_print_str("'S PIZZA.  THIS IS ");
        bc_print_str(STREETS[S]);
        bc_print_str_ln(".  PLEASE SEND A PIZZA.");

    line_780:
        bc_print_str("  DRIVER TO ");
        bc_print_str(n_str);
        bc_print_str(":  WHERE DOES ");
        bc_print_str(STREETS[S]);
        bc_print_str(" LIVE");
        A[1] = bc_input_num_default();
        A[2] = bc_input_num_default();

        T = (int)A[1] + ((int)A[2] - 1) * 4;
        if (T == S) goto line_920;

        bc_print_str("THIS IS ");
        bc_print_str(STREETS[T]);
        bc_print_str_ln(".  I DID NOT ORDER A PIZZA.");
        bc_print_str("I LIVE AT ");
        bc_print_num_semi(A[1]);
        bc_print_str(",");
        bc_print_num_ln(A[2]);
        goto line_780;

    line_920:
        bc_print_str("HELLO ");
        bc_print_str(n_str);
        bc_print_str(".  THIS IS ");
        bc_print_str(STREETS[S]);
        bc_print_str_ln(", THANKS FOR THE PIZZA.");
    }

    bc_print_ln();
    bc_print_str("DO YOU WANT TO DELIVER MORE PIZZAS");
    strcpy(a_str, bc_input_str_default());
    if (strcmp(a_str, "YES") == 0) goto line_750;

    bc_print_ln();
    bc_print_str("O.K. ");
    bc_print_str(n_str);
    bc_print_str_ln(", SEE YOU LATER!");
    bc_print_ln();

line_999:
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
