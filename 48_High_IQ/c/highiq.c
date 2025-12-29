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
#include <math.h>
#include "basic_compat.h"

/* Board state: 5 = peg, 0 = empty hole, -5 = invalid position */
static int t[10][10];   /* T(9,9) 1-indexed */

/* Tracking array for valid positions: -7 = peg present, -3 = empty hole, 0 = invalid */
static int b[71];       /* B(70) */

/* Valid board positions from DATA statements */
static const int valid_positions[] = {
    13, 14, 15, 22, 23, 24, 29, 30, 31, 32, 33, 34, 35,
    38, 39, 40, 41, 42, 43, 44, 47, 48, 49, 50, 51, 52, 53,
    58, 59, 60, 67, 68, 69
};
static const int num_positions = 33;

static void print_board_legend(void) {
    /* Lines 5-24: Print the board with position numbers */
    bc_print_str_ln("HERE IS THE BOARD:");
    bc_print_ln();
    bc_print_str_ln("          !    !    !");
    bc_print_str_ln("         13   14   15");
    bc_print_ln();
    bc_print_str_ln("          !    !    !");
    bc_print_str_ln("         22   23   24");
    bc_print_ln();
    bc_print_str_ln("!    !    !    !    !    !    !");
    bc_print_str_ln("29   30   31   32   33   34   35");
    bc_print_ln();
    bc_print_str_ln("!    !    !    !    !    !    !");
    bc_print_str_ln("38   39   40   41   42   43   44");
    bc_print_ln();
    bc_print_str_ln("!    !    !    !    !    !    !");
    bc_print_str_ln("47   48   49   50   51   52   53");
    bc_print_ln();
    bc_print_str_ln("          !    !    !");
    bc_print_str_ln("         58   59   60");
    bc_print_ln();
    bc_print_str_ln("          !    !    !");
    bc_print_str_ln("         67   68   69");
    bc_print_ln();
    bc_print_str_ln("TO SAVE TYPING TIME, A COMPRESSED VERSION OF THE GAME BOARD");
    bc_print_str_ln("WILL BE USED DURING PLAY.  REFER TO THE ABOVE ONE FOR PEG");
    bc_print_str_ln("NUMBERS.  OK, LET'S BEGIN.");
}

/* Subroutine at 500: Print compressed board */
static void print_board(void) {
    int x, y;

    for (x = 1; x <= 9; x++) {
        for (y = 1; y <= 9; y++) {
            /* Lines 525-560: Skip invalid board positions */
            if ((x - 1) * (x - 9) * (y - 1) * (y - 9) == 0) {
                continue;
            }
            if ((x - 4) * (x - 5) * (x - 6) != 0 &&
                (y - 4) * (y - 5) * (y - 6) != 0) {
                continue;
            }

            /* Print peg or empty hole */
            bc_tab(y * 2);
            if (t[x][y] == 5) {
                bc_print_str("!");
            } else {
                bc_print_str("O");
            }
        }
        bc_print_ln();
    }
}

/* Subroutine at 1000: Update board for a move */
static int update_board(int z, int p) {
    int c = 1;
    int x, y;

    for (x = 1; x <= 9; x++) {
        for (y = 1; y <= 9; y++) {
            if (c != z) {
                c = c + 1;
                continue;
            }

            /* Found source position - check direction */
            if (c + 2 == p) {
                /* Moving right */
                if (t[x][y + 1] == 0) return 0;  /* No peg to jump */
                t[x][y + 2] = 5;
                t[x][y + 1] = 0;
                b[c + 1] = -3;
            } else if (c + 18 == p) {
                /* Moving down */
                if (t[x + 1][y] == 0) return 0;  /* No peg to jump */
                t[x + 2][y] = 5;
                t[x + 1][y] = 0;
                b[c + 9] = -3;
            } else if (c - 2 == p) {
                /* Moving left */
                if (t[x][y - 1] == 0) return 0;  /* No peg to jump */
                t[x][y - 2] = 5;
                t[x][y - 1] = 0;
                b[c - 1] = -3;
            } else if (c - 18 == p) {
                /* Moving up */
                if (t[x - 1][y] == 0) return 0;  /* No peg to jump */
                t[x - 2][y] = 5;
                t[x - 1][y] = 0;
                b[c - 9] = -3;
            } else {
                return 0;  /* Invalid direction */
            }

            /* Update source and destination */
            b[z] = -3;
            b[p] = -7;
            t[x][y] = 0;
            return 1;  /* Success */
        }
    }
    return 0;  /* Position not found */
}

/* Subroutine at 1500: Check if game is over */
static int check_game_over(int *pegs_remaining) {
    int f = 0;  /* Peg counter */
    int r, c_pos, a_pos, b_pos, x, y;
    int total;
    int can_move = 0;

    for (r = 2; r <= 8; r++) {
        for (c_pos = 2; c_pos <= 8; c_pos++) {
            if (t[r][c_pos] != 5) continue;
            f = f + 1;

            /* Check horizontal moves (row direction) */
            for (a_pos = r - 1; a_pos <= r + 1; a_pos++) {
                total = 0;
                for (b_pos = c_pos - 1; b_pos <= c_pos + 1; b_pos++) {
                    total = total + t[a_pos][b_pos];
                }
                if (total == 10 && t[a_pos][c_pos] == 0) {
                    can_move = 1;
                }
            }

            /* Check vertical moves (column direction) */
            for (x = c_pos - 1; x <= c_pos + 1; x++) {
                total = 0;
                for (y = r - 1; y <= r + 1; y++) {
                    total = total + t[y][x];
                }
                if (total == 10 && t[r][x] == 0) {
                    can_move = 1;
                }
            }
        }
    }

    *pegs_remaining = f;
    return !can_move;  /* Game over if no moves possible */
}

static void init_board(void) {
    int r, c, w, m;

    /* Lines 29-60: Initialize board structure */
    for (r = 1; r <= 9; r++) {
        for (c = 1; c <= 9; c++) {
            if ((r - 4) * (r - 5) * (r - 6) == 0 ||
                (c - 4) * (c - 5) * (c - 6) == 0) {
                /* Valid position - check if edge */
                if ((r - 1) * (c - 1) * (r - 9) * (c - 9) == 0) {
                    t[r][c] = -5;  /* Edge - invalid */
                } else {
                    t[r][c] = 5;   /* Valid - has peg */
                }
            } else {
                t[r][c] = -5;  /* Invalid position */
            }
        }
    }

    /* Line 65: Center is empty */
    t[5][5] = 0;

    /* Lines 75-86: Initialize B array */
    for (w = 0; w < 71; w++) {
        b[w] = 0;
    }
    for (w = 0; w < num_positions; w++) {
        m = valid_positions[w];
        b[m] = -7;  /* Has peg */
    }
    b[41] = -3;  /* Center is empty */
}

static void run_game(void) {
    int z, p;
    int pegs;
    const char *a_str;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 1-3: Title */
    bc_tab(33);
    bc_print_str_ln("H-I-Q");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    print_board_legend();

line_28:
    init_board();
    print_board();

line_100:
    /* Lines 100-150: Get move */
    bc_print_str("MOVE WHICH PIECE");
    z = (int)bc_input_num_default();

    /* Line 110: Check if valid peg position */
    if (b[z] != -7) {
        bc_print_str_ln("ILLEGAL MOVE, TRY AGAIN...");
        goto line_100;
    }

line_140:
    bc_print_str("TO WHERE");
    p = (int)bc_input_num_default();

    /* Lines 150-180: Validate destination */
    if (b[p] == 0) {
        /* Invalid position */
        bc_print_str_ln("ILLEGAL MOVE, TRY AGAIN...");
        goto line_100;
    }
    if (b[p] == -7) {
        /* Already has peg */
        bc_print_str_ln("ILLEGAL MOVE, TRY AGAIN...");
        goto line_100;
    }
    if (z == p) {
        /* Same position */
        goto line_100;
    }
    if (((z + p) / 2) != ((z + p) / 2)) {
        /* Not integer midpoint - odd sum */
        bc_print_str_ln("ILLEGAL MOVE, TRY AGAIN...");
        goto line_100;
    }
    if ((bc_abs(z - p) - 2) * (bc_abs(z - p) - 18) != 0) {
        /* Not 2 or 18 positions apart */
        bc_print_str_ln("ILLEGAL MOVE, TRY AGAIN...");
        goto line_100;
    }

    /* Line 190: Update board */
    if (!update_board(z, p)) {
        bc_print_str_ln("ILLEGAL MOVE, TRY AGAIN...");
        goto line_100;
    }

    /* Line 200: Print updated board */
    print_board();

    /* Line 210: Check if game over */
    if (check_game_over(&pegs)) {
        bc_print_str_ln("THE GAME IS OVER.");
        bc_print_str("YOU HAD");
        bc_print_num_semi(pegs);
        bc_print_str_ln("PIECES REMAINING.");

        if (pegs == 1) {
            bc_print_str_ln("BRAVO!  YOU MADE A PERFECT SCORE!");
            bc_print_str_ln("SAVE THIS PAPER AS A RECORD OF YOUR ACCOMPLISHMENT!");
        }

        bc_print_ln();
        bc_print_str("PLAY AGAIN (YES OR NO)");
        a_str = bc_input_str_default();
        if (strcmp(a_str, "NO") == 0 || strcmp(a_str, "no") == 0) {
            bc_print_ln();
            bc_print_str_ln("SO LONG FOR NOW.");
            bc_print_ln();
            goto line_end;
        }
        goto line_28;
    }

    goto line_100;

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
