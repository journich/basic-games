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

/* DEF FNM(X) = X - 8 * INT((X-1)/8) - wraps values 1-8 cyclically */
static int fnm(int x_val) {
    return x_val - 8 * bc_int((x_val - 1) / 8.0);
}

/* Global variables */
static int a, b, c, d, e;     /* Computer's moves */
static int p, q, r, s;        /* Human's moves */
static int m_val;             /* Current move to print/get */

/* GOSUB 650 - Print computer move and get player response */
static void sub_650(void);

/* GOSUB 700 - Just print computer move */
static void sub_700(void) {
    bc_print_str("COMPUTER MOVES");
    bc_print_num_ln(m_val);
}

/* GOSUB 650 - Print computer move and get player input */
static void sub_650(void) {
    sub_700();
    bc_print_str("YOUR MOVE");
    m_val = (int)bc_input_num_default();
}

/* RND test mode */
static void rnd_test(void) {
    basic_compat_init(72);
    for (int i = 0; i < 100; i++) {
        bc_print_num_ln(bc_rnd());
    }
    basic_compat_cleanup();
}

int main(int argc, char *argv[]) {
    /* Check for --rnd-test mode */
    if (argc > 1 && strcmp(argv[1], "--rnd-test") == 0) {
        rnd_test();
        return 0;
    }

    basic_compat_init(72);

    /* 10-30: Title */
    bc_tab(30); bc_print_str_ln("TIC TAC TOE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* 120-140: Show board layout */
    bc_print_str_ln("THE GAME BOARD IS NUMBERED:");
    bc_print_ln();
    bc_print_str_ln("1  2  3");
    bc_print_str_ln("8  9  4");
    bc_print_str_ln("7  6  5");
    bc_print_ln();

line_210:
    /* 210-220: Start game */
    bc_print_ln();
    bc_print_ln();

    /* 230-250: Computer's first move - center (9) */
    a = 9;
    m_val = a;
    sub_650();
    p = m_val;

    /* 270-290: Computer's second move - adjacent to player's move */
    b = fnm(p + 1);
    m_val = b;
    sub_650();
    q = m_val;

    /* 310: Check if player blocked opposite */
    if (q == fnm(b + 4)) goto line_360;

    /* 320-350: Computer takes opposite side */
    c = fnm(b + 4);
    m_val = c;
    sub_700();
    goto line_730;

line_360:
    /* Player blocked, try different approach */
    c = fnm(b + 2);
    m_val = c;
    sub_650();
    r = m_val;

    /* 400: Check if player blocked again */
    if (r == fnm(c + 4)) goto line_450;

    /* 410-440: Take opposite of C */
    d = fnm(c + 4);
    m_val = d;
    sub_700();
    goto line_730;

line_450:
    /* Check if P is even */
    if ((int)(p / 2.0) != p / 2.0) goto line_500;

    /* 460-490: P is even - take corner */
    d = fnm(c + 7);
    m_val = d;
    sub_700();
    goto line_730;

line_500:
    /* P is odd */
    d = fnm(c + 3);
    m_val = d;
    sub_650();
    s = m_val;

    /* 540 */
    if (s == fnm(d + 4)) goto line_590;

    /* 550-580: Take opposite of D */
    e = fnm(d + 4);
    m_val = e;
    sub_700();
    goto line_730;

line_590:
    /* 590-620: Final move */
    e = fnm(d + 6);
    m_val = e;
    sub_700();

    /* 620: Draw */
    bc_print_str_ln("THE GAME IS A DRAW.");
    goto line_210;

line_730:
    /* Computer wins */
    bc_print_str_ln("AND WINS ********");
    goto line_210;

    /* 750: END - never reached in infinite loop game */
    basic_compat_cleanup();
    return 0;
}
