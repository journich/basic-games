/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2025 Tim Buchalka
 *
 * C port of a game from "BASIC Computer Games" edited by David H. Ahl (1978).
 * The original BASIC programs are Copyright (c) 1978 David H. Ahl.
 * https://en.wikipedia.org/wiki/BASIC_Computer_Games
 */


#include <string.h>
#include "basic_compat.h"

/* Global variables */
static int s[10];         /* S(9) - Board state: 0=empty, 1=player, -1=computer */
static int g, h;          /* G and H for strategy checks */
static int m_val;         /* Player's move */
static char p_str[4];     /* P$ - player's symbol */
static char q_str[4];     /* Q$ - computer's symbol */
static int i, j, k;       /* Loop counters */

/* GOSUB 1000 - Print board and check for winner */
static int sub_1000(void) {
    /* Print board */
    bc_print_ln();
    for (i = 1; i <= 9; i++) {
        bc_print_str(" ");
        if (s[i] == -1) {
            bc_print_str(q_str);
            bc_print_str(" ");
        } else if (s[i] == 0) {
            bc_print_str("  ");
        } else {
            bc_print_str(p_str);
            bc_print_str(" ");
        }

        if (i == 3 || i == 6) {
            bc_print_ln();
            bc_print_str_ln("---+---+---");
        } else if (i != 9) {
            bc_print_str("!");
        }
    }
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Check rows for winner */
    for (i = 1; i <= 7; i += 3) {
        if (s[i] != s[i + 1]) continue;
        if (s[i] != s[i + 2]) continue;
        if (s[i] == -1) return -1;  /* Computer wins */
        if (s[i] == 1) return 1;    /* Player wins */
    }

    /* Check columns for winner */
    for (i = 1; i <= 3; i++) {
        if (s[i] != s[i + 3]) continue;
        if (s[i] != s[i + 6]) continue;
        if (s[i] == -1) return -1;
        if (s[i] == 1) return 1;
    }

    /* Check for draw (board full) */
    for (i = 1; i <= 9; i++) {
        if (s[i] == 0) goto check_diagonals;
    }
    return 2;  /* Draw */

check_diagonals:
    /* Check diagonals */
    if (s[5] != g) return 0;
    if (s[1] == g && s[9] == g) {
        if (g == -1) return -1;
        return 1;
    }
    if (s[3] == g && s[7] == g) {
        if (g == -1) return -1;
        return 1;
    }

    return 0;  /* Game continues */
}

/* RND test mode */
static void rnd_test(void) {
    basic_compat_init(72);
    for (int ii = 0; ii < 100; ii++) {
        bc_print_num_ln(bc_rnd());
    }
    basic_compat_cleanup();
}

int main(int argc, char *argv[]) {
    char c_str[256];
    int result;

    /* Check for --rnd-test mode */
    if (argc > 1 && strcmp(argv[1], "--rnd-test") == 0) {
        rnd_test();
        return 0;
    }

    basic_compat_init(72);

    /* 2-6: Title */
    bc_tab(30); bc_print_str_ln("TIC-TAC-TOE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* 8-16: Show board layout */
    bc_print_str_ln("THE BOARD IS NUMBERED:");
    bc_print_str_ln(" 1  2  3");
    bc_print_str_ln(" 4  5  6");
    bc_print_str_ln(" 7  8  9");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Initialize board */
    for (i = 1; i <= 9; i++) {
        s[i] = 0;
    }

    /* 50: Get player's symbol choice */
    bc_print_str("DO YOU WANT 'X' OR 'O'");
    strcpy(c_str, bc_input_str_default());

    if (strcmp(c_str, "X") == 0) goto line_475;

    /* 60: Player chose O */
    strcpy(p_str, "O");
    strcpy(q_str, "X");

line_100:
    /* 100: Computer's turn - strategy begins */
    g = -1;
    h = 1;

    /* Check if center is empty */
    if (s[5] != 0) goto line_103;
    s[5] = -1;
    goto line_195;

line_103:
    /* 103-109: Opening moves strategy */
    if (s[5] != 1) goto line_106;
    if (s[1] != 0) goto line_110;
    s[1] = -1;
    goto line_195;

line_106:
    if (s[2] == 1 && s[1] == 0) goto line_181;
    if (s[4] == 1 && s[1] == 0) goto line_181;
    if (s[6] == 1 && s[9] == 0) goto line_189;
    if (s[8] == 1 && s[9] == 0) goto line_189;

line_110:
    if (g == 1) goto line_112;
    goto line_118;

line_112:
    /* Player made last move, check near it */
    j = 3 * bc_int((m_val - 1) / 3.0) + 1;
    if (3 * bc_int((m_val - 1) / 3.0) + 1 == m_val) k = 1;
    if (3 * bc_int((m_val - 1) / 3.0) + 2 == m_val) k = 2;
    if (3 * bc_int((m_val - 1) / 3.0) + 3 == m_val) k = 3;
    goto line_120;

line_118:
    j = 1;
    k = 1;

line_118_loop:
line_120:
    /* Check row for winning opportunity or block */
    if (s[j] != g) goto line_130;
    if (s[j + 2] != g) goto line_135;
    if (s[j + 1] != 0) goto line_150;
    s[j + 1] = -1;
    goto line_195;

line_130:
    if (s[j] == h) goto line_150;
    if (s[j + 2] != g) goto line_150;
    if (s[j + 1] != g) goto line_150;
    s[j] = -1;
    goto line_195;

line_135:
    if (s[j + 2] != 0) goto line_150;
    if (s[j + 1] != g) goto line_150;
    s[j + 2] = -1;
    goto line_195;

line_150:
    /* Check column */
    if (s[k] != g) goto line_160;
    if (s[k + 6] != g) goto line_165;
    if (s[k + 3] != 0) goto line_170;
    s[k + 3] = -1;
    goto line_195;

line_160:
    if (s[k] == h) goto line_170;
    if (s[k + 6] != g) goto line_170;
    if (s[k + 3] != g) goto line_170;
    s[k] = -1;
    goto line_195;

line_165:
    if (s[k + 6] != 0) goto line_170;
    if (s[k + 3] != g) goto line_170;
    s[k + 6] = -1;
    goto line_195;

line_170:
    goto line_450;

line_450:
    if (g == 1) goto line_465;
    if (j == 7 && k == 3) goto line_465;
    /* NEXT K,J - continue inner/outer loops */
    k++;
    if (k <= 3) goto line_120;
    k = 1;
    j += 3;
    if (j <= 7) goto line_120;

line_465:
    if (s[5] == g) goto line_171;
    goto line_175;

line_171:
    /* Check diagonals */
    if (s[3] == g && s[7] == 0) goto line_187;
    if (s[9] == g && s[1] == 0) goto line_181;
    if (s[7] == g && s[3] == 0) goto line_183;
    if (s[9] == 0 && s[1] == g) goto line_189;

line_175:
    if (g == -1) {
        g = 1;
        h = -1;
        goto line_110;
    }
    if (s[9] == 1 && s[3] == 0) goto line_182;

    /* Find any empty square */
    for (i = 2; i <= 9; i++) {
        if (s[i] != 0) continue;
        s[i] = -1;
        goto line_195;
    }
    goto line_181;

line_181:
    s[1] = -1;
    goto line_195;

line_182:
    if (s[1] == 1) {
        /* Find any empty square */
        for (i = 2; i <= 9; i++) {
            if (s[i] != 0) continue;
            s[i] = -1;
            goto line_195;
        }
    }

line_183:
    s[3] = -1;
    goto line_195;

line_187:
    s[7] = -1;
    goto line_195;

line_189:
    s[9] = -1;

line_195:
    bc_print_ln();
    bc_print_str_ln("THE COMPUTER MOVES TO...");
    result = sub_1000();
    if (result == -1) {
        bc_print_str_ln("I WIN, TURKEY!!!");
        goto line_2000;
    }
    if (result == 1) {
        bc_print_str_ln("YOU BEAT ME!! GOOD GAME.");
        goto line_2000;
    }
    if (result == 2) {
        bc_print_str_ln("IT'S A DRAW. THANK YOU.");
        goto line_2000;
    }

line_500:
    /* Player's turn */
    bc_print_ln();
    bc_print_str("WHERE DO YOU MOVE");
    m_val = (int)bc_input_num_default();

    if (m_val == 0) {
        bc_print_str_ln("THANKS FOR THE GAME.");
        goto line_2000;
    }

    if (m_val > 9) goto line_506;
    if (s[m_val] == 0) goto line_510;

line_506:
    bc_print_str_ln("THAT SQUARE IS OCCUPIED.");
    bc_print_ln();
    bc_print_ln();
    goto line_500;

line_510:
    g = 1;
    s[m_val] = 1;
    result = sub_1000();
    if (result == -1) {
        bc_print_str_ln("I WIN, TURKEY!!!");
        goto line_2000;
    }
    if (result == 1) {
        bc_print_str_ln("YOU BEAT ME!! GOOD GAME.");
        goto line_2000;
    }
    if (result == 2) {
        bc_print_str_ln("IT'S A DRAW. THANK YOU.");
        goto line_2000;
    }
    goto line_100;

line_475:
    strcpy(p_str, "X");
    strcpy(q_str, "O");
    goto line_500;

line_2000:
    basic_compat_cleanup();
    return 0;
}
