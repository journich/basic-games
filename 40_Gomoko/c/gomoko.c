/*
 * Gomoko - C Port
 * From "BASIC Computer Games" by David Ahl (1978)
 *
 * The Oriental game of Gomoku (Five in a Row). Players alternate placing
 * markers on a grid, trying to get 5 in a row. This simple version has
 * the computer playing defensively near your last move.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basic_compat.h"

static int a[20][20];  /* Board (1-indexed, up to 19x19) */
static int n;          /* Board size */
static int l;          /* Bounds check result */

/* Subroutine at 910: Check if x,y is within bounds */
static void check_bounds(int x, int y) {
    l = 1;
    if (x < 1 || x > n || y < 1 || y > n) {
        l = 0;
    }
}

/* Subroutine at 810: Print the board */
static void print_board(void) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            bc_print_num_semi(a[i][j]);
        }
        bc_print_ln();
    }
    bc_print_ln();
}

static void run_game(void) {
    int i, j, x, y;
    int e, f;
    int q;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-6: Title */
    bc_tab(33);
    bc_print_str_ln("GOMOKO");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 10-90: Instructions */
    bc_print_str_ln("WELCOME TO THE ORIENTAL GAME OF GOMOKO.");
    bc_print_ln();
    bc_print_str_ln("THE GAME IS PLAYED ON AN N BY N GRID OF A SIZE");
    bc_print_str_ln("THAT YOU SPECIFY.  DURING YOUR PLAY, YOU MAY COVER ONE GRID");
    bc_print_str_ln("INTERSECTION WITH A MARKER. THE OBJECT OF THE GAME IS TO GET");
    bc_print_str_ln("5 ADJACENT MARKERS IN A ROW -- HORIZONTALLY, VERTICALLY, OR");
    bc_print_str_ln("DIAGONALLY.  ON THE BOARD DIAGRAM, YOUR MOVES ARE MARKED");
    bc_print_str_ln("WITH A '1' AND THE COMPUTER MOVES WITH A '2'.");
    bc_print_ln();
    bc_print_str_ln("THE COMPUTER DOES NOT KEEP TRACK OF WHO HAS WON.");
    bc_print_str_ln("TO END THE GAME, TYPE -1,-1 FOR YOUR MOVE.");
    bc_print_ln();

line_110:
    /* Lines 110-120: Get board size */
    bc_print_str("WHAT IS YOUR BOARD SIZE (MIN 7/ MAX 19)");
    n = (int)bc_input_num_default();
    if (n <= 6 || n >= 20) {
        bc_print_str_ln("I SAID, THE MINIMUM IS 7, THE MAXIMUM IS 19.");
        goto line_110;
    }

    /* Line 210: Initialize board */
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            a[i][j] = 0;
        }
    }

    /* Line 300 */
    bc_print_ln();
    bc_print_str_ln("WE ALTERNATE MOVES.  YOU GO FIRST...");
    bc_print_ln();

line_310:
    /* Lines 310-320: Get player's move */
    bc_print_str("YOUR PLAY (I,J)");
    i = (int)bc_input_num_default();
    j = (int)bc_input_num_default();
    bc_print_ln();

    /* Line 320: Check for quit */
    if (i == -1) {
        bc_print_ln();
        bc_print_str_ln("THANKS FOR THE GAME!!");
        bc_print_str("PLAY AGAIN (1 FOR YES, 0 FOR NO)");
        q = (int)bc_input_num_default();
        if (q == 1) goto line_110;
        goto line_end;
    }

    /* Lines 330-340: Check bounds */
    x = i;
    y = j;
    check_bounds(x, y);
    if (l != 1) {
        bc_print_str_ln("ILLEGAL MOVE.  TRY AGAIN...");
        goto line_310;
    }

    /* Lines 410-420: Check if square is occupied */
    if (a[i][j] != 0) {
        bc_print_str_ln("SQUARE OCCUPIED.  TRY AGAIN...");
        goto line_310;
    }

    /* Line 440: Mark player's move */
    a[i][j] = 1;

    /* Lines 500-590: Computer tries intelligent move (adjacent to player) */
    for (e = -1; e <= 1; e++) {
        for (f = -1; f <= 1; f++) {
            /* Line 510: Skip if e+f-e*f=0 (which means (e=0 AND f=0) OR (e=f AND e!=0)) */
            if (e + f - e * f == 0) continue;

            x = i + e;
            y = j + f;
            check_bounds(x, y);
            if (l == 0) continue;

            if (a[x][y] == 1) {
                /* Found adjacent player piece - try opposite side */
                x = i - e;
                y = j - f;
                check_bounds(x, y);
                if (l == 0) goto line_610;
                if (a[x][y] == 0) {
                    a[x][y] = 2;
                    print_board();
                    goto line_310;
                }
            }
        }
    }

line_610:
    /* Lines 600-660: Computer makes random move */
    do {
        x = bc_int(n * bc_rnd() + 1);
        y = bc_int(n * bc_rnd() + 1);
        check_bounds(x, y);
    } while (l == 0 || a[x][y] != 0);

    a[x][y] = 2;
    print_board();
    goto line_310;

line_end:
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
