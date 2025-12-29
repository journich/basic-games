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

/* Global variables matching BASIC */
static double x[65];      /* Board state: X(64), 1-indexed */
static double l[77];      /* Line sums: L(76), 1-indexed */
static int m_data[77][5]; /* M(76,4) - winning line positions, 1-indexed */
static int y[17];         /* Y(16) - preferred positions, 1-indexed */
static int z;             /* Current preferred position index */
static int j1, j2, k1, k2, k3; /* Temp variables */
static int m_val;         /* Current position value for conversion */
static int i, j, k;       /* Loop counters */
static double l_val;      /* Temp for L(I) */
static int s_val;         /* For plane search */
static int a_val;         /* For corner calculation */
static double s_frac;     /* S as fraction (1/8 or 0) */
static int p_val;         /* For plane sum */

/* DATA values for Y array (preferred positions) */
static const int y_data[] = {1,49,52,4,13,61,64,16,22,39,23,38,26,42,27,43};

/* DATA values for M array (76 winning lines, each with 4 positions) */
static const int m_data_init[] = {
    /* Lines 1-16: rows within levels */
    1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15,16,
    17,18,19,20, 21,22,23,24, 25,26,27,28, 29,30,31,32,
    33,34,35,36, 37,38,39,40, 41,42,43,44, 45,46,47,48,
    49,50,51,52, 53,54,55,56, 57,58,59,60, 61,62,63,64,
    /* Lines 17-32: columns across levels vertically (down) */
    1,17,33,49, 5,21,37,53, 9,25,41,57, 13,29,45,61,
    2,18,34,50, 6,22,38,54, 10,26,42,58, 14,30,46,62,
    3,19,35,51, 7,23,39,55, 11,27,43,59, 15,31,47,63,
    4,20,36,52, 8,24,40,56, 12,28,44,60, 16,32,48,64,
    /* Lines 33-48: columns within levels (front to back) */
    1,5,9,13, 17,21,25,29, 33,37,41,45, 49,53,57,61,
    2,6,10,14, 18,22,26,30, 34,38,42,46, 50,54,58,62,
    3,7,11,15, 19,23,27,31, 35,39,43,47, 51,55,59,63,
    4,8,12,16, 20,24,28,32, 36,40,44,48, 52,56,60,64,
    /* Lines 49-56: diagonals in horizontal planes */
    1,6,11,16, 17,22,27,32, 33,38,43,48, 49,54,59,64,
    13,10,7,4, 29,26,23,20, 45,42,39,36, 61,58,55,52,
    /* Lines 57-64: diagonals in vertical planes (front/back) */
    1,21,41,61, 2,22,42,62, 3,23,43,63, 4,24,44,64,
    49,37,25,13, 50,38,26,14, 51,39,27,15, 52,40,28,16,
    /* Lines 65-72: diagonals in vertical planes (left/right) */
    1,18,35,52, 5,22,39,56, 9,26,43,60, 13,30,47,64,
    49,34,19,4, 53,38,23,8, 57,42,27,12, 61,46,31,16,
    /* Lines 73-76: space diagonals */
    1,22,43,64, 16,27,38,49, 4,23,42,61, 13,26,39,52
};

/* GOSUB 1570 - Convert M to 3-digit format and print */
static void sub_1570(void) {
    k1 = bc_int((m_val - 1) / 16.0) + 1;
    j2 = m_val - 16 * (k1 - 1);
    k2 = bc_int((j2 - 1) / 4.0) + 1;
    k3 = m_val - (k1 - 1) * 16 - (k2 - 1) * 4;
    m_val = k1 * 100 + k2 * 10 + k3;
    bc_print_num_semi(m_val);
}

/* GOSUB 1640 - Calculate L(S) for all lines */
static void sub_1640(void) {
    for (int s = 1; s <= 76; s++) {
        int j1_temp = m_data[s][1];
        int j2_temp = m_data[s][2];
        int j3_temp = m_data[s][3];
        int j4_temp = m_data[s][4];
        l[s] = x[j1_temp] + x[j2_temp] + x[j3_temp] + x[j4_temp];
    }
}

/* GOSUB 2500 - Clear 1/8 values from board */
static void sub_2500(void) {
    for (int ii = 1; ii <= 64; ii++) {
        if (x[ii] == 0.125) {
            x[ii] = 0;
        }
    }
}

/* GOSUB 2550 - Print board */
static void sub_2550(void) {
    int xx_loop, i_loop, j_loop, i1_loop, k_loop;
    double q_val;

    for (xx_loop = 1; xx_loop <= 9; xx_loop++) bc_print_ln();

    for (i_loop = 1; i_loop <= 4; i_loop++) {
        for (j_loop = 1; j_loop <= 4; j_loop++) {
            for (i1_loop = 1; i1_loop <= j_loop; i1_loop++) {
                bc_print_str("   ");
            }
            for (k_loop = 1; k_loop <= 4; k_loop++) {
                q_val = 16 * i_loop + 4 * j_loop + k_loop - 20;
                int q_idx = (int)q_val;
                if (x[q_idx] == 0) {
                    bc_print_str("( )      ");
                }
                if (x[q_idx] == 5) {
                    bc_print_str("(M)      ");
                }
                if (x[q_idx] == 1) {
                    bc_print_str("(Y)      ");
                }
                if (x[q_idx] == 0.125) {
                    bc_print_str("( )      ");
                }
            }
            bc_print_ln();
            bc_print_ln();
        }
        bc_print_ln();
        bc_print_ln();
    }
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
    char s_str[256];
    char x_str[256];

    /* Check for --rnd-test mode */
    if (argc > 1 && strcmp(argv[1], "--rnd-test") == 0) {
        rnd_test();
        return 0;
    }

    basic_compat_init(72);

    /* 50: PRINT CHR$(26) - clear screen (skip for compatibility) */
    /* 100-120: Title */
    bc_tab(33); bc_print_str_ln("QUBIC");
    bc_print_ln();
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* 210-260: Ask for instructions */
line_210:
    bc_print_str("DO YOU WANT INSTRUCTIONS");

line_220:
    strcpy(c_str, bc_input_str_default());
    if (bc_len(c_str) > 0 && c_str[0] == 'N') goto line_315;
    if (bc_len(c_str) > 0 && c_str[0] == 'Y') goto line_265;
    bc_print_str("INCORRECT ANSWER.  PLEASE TYPE 'YES' OR 'NO'");
    goto line_220;

line_265:
    bc_print_ln();
    bc_print_str_ln("THE GAME IS TIC-TAC-TOE IN A 4 X 4 X 4 CUBE.");
    bc_print_str_ln("EACH MOVE IS INDICATED BY A 3 DIGIT NUMBER, WITH EACH");
    bc_print_str_ln("DIGIT BETWEEN 1 AND 4 INCLUSIVE.  THE DIGITS INDICATE THE");
    bc_print_str_ln("LEVEL, ROW, AND COLUMN, RESPECTIVELY, OF THE OCCUPIED");
    bc_print_str_ln("PLACE.  ");
    bc_print_ln();
    bc_print_str_ln("TO PRINT THE PLAYING BOARD, TYPE 0 (ZERO) AS YOUR MOVE.");
    bc_print_str_ln("THE PROGRAM WILL PRINT THE BOARD WITH YOUR MOVES INDI-");
    bc_print_str_ln("CATED WITH A (Y), THE MACHINE'S MOVES WITH AN (M), AND");
    bc_print_str_ln("UNUSED SQUARES WITH A ( ).  OUTPUT IS ON PAPER.");
    bc_print_ln();
    bc_print_str_ln("TO STOP THE PROGRAM RUN, TYPE 1 AS YOUR MOVE.");
    bc_print_ln();
    bc_print_ln();

line_315:
    /* 315: Initialize arrays */
    /* DIM X(64), L(76), M(76,4), Y(16) - already static */

    /* 320-340: Read Y data */
    for (i = 1; i <= 16; i++) {
        y[i] = y_data[i - 1];
    }

    /* 350-390: Read M data */
    for (i = 1; i <= 76; i++) {
        for (j = 1; j <= 4; j++) {
            m_data[i][j] = m_data_init[(i - 1) * 4 + (j - 1)];
        }
    }

    /* 400-420: Initialize board */
    for (i = 1; i <= 64; i++) {
        x[i] = 0;
    }

    /* 430: Z = 1 */
    z = 1;

    /* 440-490: Ask who moves first */
    bc_print_str("DO YOU WANT TO MOVE FIRST");

line_450:
    strcpy(s_str, bc_input_str_default());
    if (bc_len(s_str) > 0 && s_str[0] == 'N') goto line_630;
    if (bc_len(s_str) > 0 && s_str[0] == 'Y') goto line_500;
    bc_print_str("INCORRECT ANSWER.  PLEASE TYPE 'YES' OR 'NO'.");
    goto line_450;

line_500:
    bc_print_str_ln(" ");
    bc_print_str("YOUR MOVE");

line_520:
    j1 = (int)bc_input_num_default();

    /* 521 */
    if (j1 == 1) goto line_2770;

    /* 522-524 */
    if (j1 != 0) goto line_525;
    sub_2550();
    goto line_500;

line_525:
    if (j1 < 111) goto line_2750;
    if (j1 > 444) goto line_2750;

    /* 530: Clear fractional values */
    sub_2500();

    /* 540-580: Convert input to array index */
    k1 = bc_int(j1 / 100.0);
    j2 = j1 - k1 * 100;
    k2 = bc_int(j2 / 10.0);
    k3 = j1 - k1 * 100 - k2 * 10;
    m_val = 16 * k1 + 4 * k2 + k3 - 20;

    /* 590-610: Check if square is used */
    if (x[m_val] == 0) goto line_620;
    bc_print_str_ln("THAT SQUARE IS USED, TRY AGAIN.");
    goto line_500;

line_620:
    x[m_val] = 1;

line_630:
    /* 630: Calculate line sums */
    sub_1640();

    /* 640-710: Main AI loop */
    j = 1;

line_650:
    i = 1;

line_660:
    if (j == 1) goto line_720;
    if (j == 2) goto line_790;
    if (j == 3) goto line_930;

line_690:
    i = i + 1;
    if (i <= 76) goto line_660;

line_700:
    j = j + 1;
    if (j <= 3) goto line_650;

    /* 710 */
    goto line_1300;

line_720:
    /* Check if player wins (L(I) == 4) */
    if (l[i] != 4) goto line_690;
    bc_print_str("YOU WIN AS FOLLOWS");
    for (j = 1; j <= 4; j++) {
        m_val = m_data[i][j];
        sub_1570();
    }
    goto line_1490;

line_790:
    /* Check if machine can win (L(I) == 15, i.e., 3 fives + 0) */
    if (l[i] != 15) goto line_690;
    for (j = 1; j <= 4; j++) {
        m_val = m_data[i][j];
        if (x[m_val] != 0) goto line_860;
        x[m_val] = 5;
        bc_print_str("MACHINE MOVES TO");
        sub_1570();
line_860:
        ;
    }
    bc_print_str_ln(", AND WINS AS FOLLOWS");
    for (j = 1; j <= 4; j++) {
        m_val = m_data[i][j];
        sub_1570();
    }
    goto line_1490;

line_930:
    /* Block player about to win (L(I) == 3) */
    if (l[i] != 3) goto line_690;
    bc_print_str("NICE TRY. MACHINE MOVES TO");
    for (j = 1; j <= 4; j++) {
        m_val = m_data[i][j];
        if (x[m_val] != 0) goto line_1010;
        x[m_val] = 5;
        sub_1570();
        goto line_500;
line_1010:
        ;
    }
    goto line_1300;

line_1030:
    /* Mark potential winning squares for player */
    i = 1;

line_1040:
    l[i] = x[m_data[i][1]] + x[m_data[i][2]] + x[m_data[i][3]] + x[m_data[i][4]];
    l_val = l[i];
    if (l_val < 2) goto line_1130;
    if (l_val >= 3) goto line_1130;
    if (l_val > 2) goto line_2230;
    for (j = 1; j <= 4; j++) {
        if (x[m_data[i][j]] != 0) goto line_1120;
        x[m_data[i][j]] = 0.125;
line_1120:
        ;
    }

line_1130:
    i = i + 1;
    if (i <= 76) goto line_1040;

    /* 1140 */
    sub_1640();

    /* 1150-1180: Look for strategic move */
    i = 1;

line_1160:
    if (l[i] == 0.5) goto line_2360;
    if (l[i] == 1 + 0.375) goto line_2360;
    i = i + 1;
    if (i <= 76) goto line_1160;

    /* 1190 */
    goto line_1830;

line_1200:
    /* Take preferred position */
    z = 1;

line_1210:
    if (x[y[z]] == 0) goto line_1250;
    z = z + 1;
    if (z != 17) goto line_1210;
    goto line_1720;

line_1250:
    m_val = y[z];
    x[m_val] = 5;
    bc_print_str("MACHINE MOVES TO");
    sub_1570();
    goto line_500;

line_1300:
    /* AI strategic move - mark potential winning squares for machine */
    i = 1;

line_1320:
    l[i] = x[m_data[i][1]] + x[m_data[i][2]] + x[m_data[i][3]] + x[m_data[i][4]];
    l_val = l[i];
    if (l_val < 10) goto line_1410;
    if (l_val >= 11) goto line_1410;
    if (l_val > 10) goto line_2230;
    for (j = 1; j <= 4; j++) {
        if (x[m_data[i][j]] != 0) goto line_1400;
        x[m_data[i][j]] = 0.125;
line_1400:
        ;
    }

line_1410:
    i = i + 1;
    if (i <= 76) goto line_1320;

    /* 1420 */
    sub_1640();

    /* 1430-1460: Look for winning position */
    i = 1;

line_1440:
    if (l[i] == 0.5) goto line_2360;
    if (l[i] == 5 + 0.375) goto line_2360;
    i = i + 1;
    if (i <= 76) goto line_1440;

    /* 1470 */
    sub_2500();

    /* 1480 */
    goto line_1030;

line_1490:
    /* End of game */
    bc_print_str_ln(" ");
    bc_print_str("DO YOU WANT TO TRY ANOTHER GAME");

line_1510:
    strcpy(x_str, bc_input_str_default());
    if (bc_len(x_str) > 0 && x_str[0] == 'Y') goto line_400;
    if (bc_len(x_str) > 0 && x_str[0] == 'N') goto line_1560;
    bc_print_str("INCORRECT ANSWER. PLEASE TYPE 'YES' OR 'NO'");
    goto line_1510;

line_400:
    /* Restart game - reinitialize board */
    for (i = 1; i <= 64; i++) {
        x[i] = 0;
    }
    z = 1;
    bc_print_str("DO YOU WANT TO MOVE FIRST");
    goto line_450;

line_1560:
    basic_compat_cleanup();
    return 0;

line_1720:
    /* Find any empty square */
    for (i = 1; i <= 64; i++) {
        if (x[i] != 0) goto line_1800;
        x[i] = 5;
        m_val = i;
        bc_print_str("MACHINE LIKES");
        sub_1570();
        bc_print_str_ln(" ");
        goto line_500;
line_1800:
        ;
    }
    bc_print_str_ln("THE GAME IS A DRAW.");
    goto line_1490;

line_1830:
    /* Plane-based strategy */
    for (k = 1; k <= 18; k++) {
        p_val = 0;
        for (i = 4 * k - 3; i <= 4 * k; i++) {
            for (j = 1; j <= 4; j++) {
                p_val = p_val + (int)x[m_data[i][j]];
            }
        }
        if (p_val < 4) goto line_1940;
        if (p_val < 5) goto line_1970;
        if (p_val < 9) goto line_1940;
        if (p_val < 10) goto line_1970;
line_1940:
        ;
    }
    sub_2500();
    goto line_1200;

line_1970:
    s_frac = 0.125;

line_1980:
    for (i = 4 * k - 3; i <= 4 * k; i++) {
        /* 1990: GOTO 2370 */
        goto line_2370_inner;
line_2000:
        ;
    }
    s_frac = 0;
    goto line_1980;

line_2230:
    /* Machine must take this square */
    for (j = 1; j <= 4; j++) {
        if (x[m_data[i][j]] != 0.125) goto line_2330;
        x[m_data[i][j]] = 5;
        if (l[i] < 5) goto line_2290;
        bc_print_str("LET'S SEE YOU GET OUT OF THIS:  MACHINE MOVES TO");
        goto line_2300;
line_2290:
        bc_print_str("YOU FOX.  JUST IN THE NICK OF TIME, MACHINE MOVES TO");
line_2300:
        m_val = m_data[i][j];
        sub_1570();
        goto line_500;
line_2330:
        ;
    }
    bc_print_str_ln("MACHINE CONCEDES THIS GAME.");
    goto line_1490;

line_2360:
    s_frac = 0.125;

line_2370:
    if (i - bc_int(i / 4.0) * 4 > 1) goto line_2400;
    a_val = 1;
    goto line_2410;

line_2400:
    a_val = 2;

line_2410:
    for (j = a_val; (5 - 2 * a_val > 0) ? (j <= 5 - a_val) : (j >= 5 - a_val); j += 5 - 2 * a_val) {
        if (x[m_data[i][j]] == s_frac) goto line_2450;
    }
    goto line_2000_return;

line_2450:
    x[m_data[i][j]] = 5;
    m_val = m_data[i][j];
    bc_print_str("MACHINE TAKES");
    sub_1570();
    goto line_500;

line_2370_inner:
    /* Inner version of 2370 for the plane loop */
    if (i - bc_int(i / 4.0) * 4 > 1) {
        a_val = 2;
    } else {
        a_val = 1;
    }
    for (j = a_val; (5 - 2 * a_val > 0) ? (j <= 5 - a_val) : (j >= 5 - a_val); j += 5 - 2 * a_val) {
        if (x[m_data[i][j]] == s_frac) {
            x[m_data[i][j]] = 5;
            m_val = m_data[i][j];
            bc_print_str("MACHINE TAKES");
            sub_1570();
            goto line_500;
        }
    }
    goto line_2000;

line_2000_return:
    /* Return point from 2370 when no move found, continues outer loop */
    i = i + 1;
    if (i <= 76) goto line_1160;
    goto line_1830;

line_2750:
    bc_print_str("INCORRECT MOVE, RETYPE IT--");
    goto line_520;

line_2770:
    basic_compat_cleanup();
    return 0;
}
