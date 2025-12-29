/*
 * Life for Two - C Port
 * From "BASIC Computer Games" by David Ahl
 *
 * A two-player variant of Conway's Game of Life where each player
 * places pieces and they battle to survive.
 *
 * C port using the Altair-C-Basic compatibility layer for
 * 100% output compatibility with the original BASIC version.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basic_compat.h"

/* Global variables matching BASIC program */
static int n[7][7];             /* N(6,6) - cell grid */
static int k_data[19];          /* K(18) - survival/birth patterns */
static int a_data[17];          /* A(16) - direction offsets */
static int x_arr[3];            /* X(2) - X coordinates for input */
static int y_arr[3];            /* Y(2) - Y coordinates for input */
static int m2, m3;              /* Population counters for each player */
static int b;                   /* Current player */
static int o1;                  /* Loop variable */

/* Forward declarations for GOSUB equivalents */
static void sub_50(void);       /* Apply neighbor counts */
static void sub_90(void);       /* Print board */
static void sub_200(void);      /* Calculate neighbor influence */
static void sub_300(void);      /* Process cell state */
static int sub_700(void);       /* Input coordinates - returns 1 if B=99 */

static void run_game(void) {
    int j, k, k1, p1;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 2-6: Title */
    bc_tab(33); bc_print_str_ln("LIFE2");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 7: Initialize arrays - already done with static allocation */

    /* Line 8-9: DATA for K array (survival patterns) */
    k_data[1] = 3;
    k_data[2] = 102;
    k_data[3] = 103;
    k_data[4] = 120;
    k_data[5] = 130;
    k_data[6] = 121;
    k_data[7] = 112;
    k_data[8] = 111;
    k_data[9] = 12;
    k_data[10] = 21;
    k_data[11] = 30;
    k_data[12] = 1020;
    k_data[13] = 1030;
    k_data[14] = 1011;
    k_data[15] = 1021;
    k_data[16] = 1003;
    k_data[17] = 1002;
    k_data[18] = 1012;

    /* Line 13-14: DATA for A array (direction offsets) */
    a_data[1] = -1;
    a_data[2] = 0;
    a_data[3] = 1;
    a_data[4] = 0;
    a_data[5] = 0;
    a_data[6] = -1;
    a_data[7] = 0;
    a_data[8] = 1;
    a_data[9] = -1;
    a_data[10] = -1;
    a_data[11] = 1;
    a_data[12] = -1;
    a_data[13] = -1;
    a_data[14] = 1;
    a_data[15] = 1;
    a_data[16] = 1;

    /* Line 500-542: Game initialization */
line_500:
    bc_tab(10); bc_print_str_ln("U.B. LIFE GAME");

    /* Line 505: Reset population counters */
    m2 = 0;
    m3 = 0;

    /* Line 510-517: Clear the board */
    for (j = 1; j <= 5; j++) {
        for (k = 1; k <= 5; k++) {
            n[j][k] = 0;
        }
    }

    /* Line 519-542: Each player places 3 pieces */
    for (b = 1; b <= 2; b++) {
        p1 = 3;
        if (b == 2) p1 = 30;

        bc_print_ln();
        bc_print_str("PLAYER"); bc_print_num_semi((double)b);
        bc_print_str_ln(" - 3 LIVE PIECES.");

        for (k1 = 1; k1 <= 3; k1++) {
            sub_700();
            n[x_arr[b]][y_arr[b]] = p1;
        }
    }

line_559:
    /* Line 559: Print board */
    sub_90();

line_560:
    /* Line 560: Calculate neighbor influences and check winners */
    bc_print_ln();
    sub_50();

    /* Line 570-575: Check for winner */
    if (m2 == 0 && m3 == 0) {
        /* Line 574: Draw */
        bc_print_ln();
        bc_print_str_ln("A DRAW");
        goto line_999;
    }
    if (m3 == 0) {
        b = 1;
        goto line_575;
    }
    if (m2 == 0) {
        b = 2;
        goto line_575;
    }
    goto line_580;

line_575:
    bc_print_ln();
    bc_print_str("PLAYER"); bc_print_num_semi((double)b);
    bc_print_str_ln("IS THE WINNER");
    goto line_999;

line_580:
    /* Line 580-582: Each player adds one piece */
    for (b = 1; b <= 2; b++) {
        bc_print_ln();
        bc_print_ln();
        bc_print_str("PLAYER"); bc_print_num_semi((double)b);
        if (sub_700()) {
            /* B was set to 99 - same coord situation */
            goto line_560;
        }
    }

    /* Line 586: Place the new pieces */
    n[x_arr[1]][y_arr[1]] = 100;
    n[x_arr[2]][y_arr[2]] = 1000;

    /* Line 596: Loop back */
    goto line_560;

line_999:
    basic_compat_cleanup();
    return;
}

/* GOSUB 50 - Apply neighbor counts to all cells */
static void sub_50(void) {
    int j, k;
    for (j = 1; j <= 5; j++) {
        for (k = 1; k <= 5; k++) {
            if (n[j][k] > 99) {
                sub_200();
            }
        }
    }
    k = 0;
    m2 = 0;
    m3 = 0;

    /* Actually this is part of sub_90 in the original - but called from line 560 */
    /* The sub_50 in original flows into sub_90 at line 99 */
    /* Let me reconsider - line 50-65 is the first loop, then 90+ is the print */
}

/* GOSUB 90 - Print board and evaluate cells */
static void sub_90(void) {
    int j, k;

    /* First calculate neighbor influence */
    for (j = 1; j <= 5; j++) {
        for (k = 1; k <= 5; k++) {
            if (n[j][k] > 99) {
                /* Inline sub_200 for this cell */
                int bb = 1;
                if (n[j][k] > 999) bb = 10;
                for (o1 = 1; o1 <= 15; o1 += 2) {
                    n[j + a_data[o1]][k + a_data[o1 + 1]] += bb;
                }
            }
        }
    }

    k = 0;
    m2 = 0;
    m3 = 0;

    /* Line 99-125: Print board with coordinates */
    for (j = 0; j <= 6; j++) {
        bc_print_ln();
        for (k = 0; k <= 6; k++) {
            /* Line 101-103: Top row */
            if (j == 0 || j == 6) {
                if (k == 6) {
                    bc_print_num_semi(0);
                    goto line_125;
                }
                bc_print_num_semi((double)k);
                goto line_120;
            }
            /* Line 105-107: Left/right column */
            if (k == 0 || k == 6) {
                if (j == 6) {
                    bc_print_num_ln(0);
                    goto line_126;
                }
                bc_print_num_semi((double)j);
                goto line_120;
            }
            /* Line 110: Process cell */
            sub_300();
line_120:
            ;
        }
line_125:
        ;
    }
line_126:
    return;
}

/* GOSUB 200 - Calculate neighbor influence for cell at current j,k */
/* Note: This is called with j,k from the surrounding loop context */
/* For a cleaner implementation, we inline this in sub_90 */
static void sub_200(void) {
    /* This function is now inlined in sub_90 */
}

/* Variables for sub_300 - needs access to current j,k from sub_90 */
static int current_j, current_k;

/* GOSUB 300 - Process cell state at position j,k */
static void sub_300(void) {
    /* Get current position from calling context - we need to restructure */
    /* The original uses J,K from the surrounding FOR loops */
}

/* Input coordinates - returns 1 if B was set to 99 (same coord situation) */
static int sub_700(void) {
    char input_buf[256];
    const char *input_str;
    double y_val, x_val;
    int comma_pos;

line_700:
    bc_print_str_ln("X,Y");
    bc_print_str("XXXXXX");
    bc_print_str(bc_chr(13));
    bc_print_str("$$$$$$");
    bc_print_str(bc_chr(13));
    bc_print_str("&&&&&&");
    bc_print_str(bc_chr(13));

    /* Line 701: INPUT Y(B),X(B) - note the order is Y,X in original! */
    input_str = bc_input_str_default();
    strcpy(input_buf, input_str);

    /* Parse comma-separated input */
    comma_pos = -1;
    for (int i = 0; input_buf[i]; i++) {
        if (input_buf[i] == ',') {
            comma_pos = i;
            input_buf[i] = '\0';
            break;
        }
    }

    if (comma_pos < 0) {
        goto line_750;
    }

    y_val = bc_val(input_buf);
    x_val = bc_val(&input_buf[comma_pos + 1]);

    y_arr[b] = (int)y_val;
    x_arr[b] = (int)x_val;

    /* Line 705-706: Check X bounds */
    if (x_arr[b] > 5 || x_arr[b] <= 0) {
        goto line_750;
    }

    /* Line 708-710: Check Y bounds */
    if (y_arr[b] > 5 || y_arr[b] <= 0) {
        goto line_750;
    }

    /* Line 715: Check if cell is occupied */
    if (n[x_arr[b]][y_arr[b]] != 0) {
        goto line_750;
    }

    /* Line 720: Player 1 returns immediately */
    if (b == 1) {
        return 0;
    }

    /* Line 725: Check if both players chose same coord */
    if (x_arr[1] == x_arr[2] && y_arr[1] == y_arr[2]) {
        goto line_740;
    }

    /* Line 730: Valid input */
    return 0;

line_740:
    bc_print_str_ln("SAME COORD.  SET TO 0");
    n[x_arr[b] + 1][y_arr[b] + 1] = 0;
    b = 99;
    return 1;

line_750:
    bc_print_str_ln("ILLEGAL COORDS. RETYPE");
    goto line_700;
}

/* Main game with proper board printing that evaluates cells */
static void run_game_proper(void) {
    int j, k, k1, p1;
    int bb;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 2-6: Title */
    bc_tab(33); bc_print_str_ln("LIFE2");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Initialize DATA arrays */
    k_data[1] = 3;    k_data[2] = 102;  k_data[3] = 103;
    k_data[4] = 120;  k_data[5] = 130;  k_data[6] = 121;
    k_data[7] = 112;  k_data[8] = 111;  k_data[9] = 12;
    k_data[10] = 21;  k_data[11] = 30;  k_data[12] = 1020;
    k_data[13] = 1030; k_data[14] = 1011; k_data[15] = 1021;
    k_data[16] = 1003; k_data[17] = 1002; k_data[18] = 1012;

    a_data[1] = -1;  a_data[2] = 0;   a_data[3] = 1;   a_data[4] = 0;
    a_data[5] = 0;   a_data[6] = -1;  a_data[7] = 0;   a_data[8] = 1;
    a_data[9] = -1;  a_data[10] = -1; a_data[11] = 1;  a_data[12] = -1;
    a_data[13] = -1; a_data[14] = 1;  a_data[15] = 1;  a_data[16] = 1;

line_500_new:
    bc_tab(10); bc_print_str_ln("U.B. LIFE GAME");
    m2 = 0;
    m3 = 0;

    /* Clear the board */
    for (j = 0; j <= 6; j++) {
        for (k = 0; k <= 6; k++) {
            n[j][k] = 0;
        }
    }

    /* Each player places 3 pieces */
    for (b = 1; b <= 2; b++) {
        p1 = 3;
        if (b == 2) p1 = 30;

        bc_print_ln();
        bc_print_str("PLAYER"); bc_print_num_semi((double)b);
        bc_print_str_ln(" - 3 LIVE PIECES.");

        for (k1 = 1; k1 <= 3; k1++) {
            sub_700();
            n[x_arr[b]][y_arr[b]] = p1;
        }
    }

line_559_new:
    /* GOSUB 90 - Print board */
    /* First, apply neighbor influence (GOSUB 50) */
    for (j = 1; j <= 5; j++) {
        for (k = 1; k <= 5; k++) {
            if (n[j][k] > 99) {
                bb = 1;
                if (n[j][k] > 999) bb = 10;
                for (o1 = 1; o1 <= 15; o1 += 2) {
                    n[j + a_data[o1]][k + a_data[o1 + 1]] += bb;
                }
            }
        }
    }

    k = 0;
    m2 = 0;
    m3 = 0;

    /* Print board */
    for (j = 0; j <= 6; j++) {
        bc_print_ln();
        for (k = 0; k <= 6; k++) {
            if (j == 0 || j == 6) {
                if (k == 6) {
                    bc_print_num_semi(0);
                    continue;
                }
                bc_print_num_semi((double)k);
                continue;
            }
            if (k == 0 || k == 6) {
                if (j == 6) {
                    bc_print_num_ln(0);
                    break;
                }
                bc_print_num_semi((double)j);
                continue;
            }
            /* GOSUB 300 - Process cell */
            if (n[j][k] < 3) {
                n[j][k] = 0;
                bc_print_str("   ");
            } else {
                int found = 0;
                for (o1 = 1; o1 <= 18; o1++) {
                    if (n[j][k] == k_data[o1]) {
                        found = 1;
                        if (o1 > 9) {
                            n[j][k] = 1000;
                            m3++;
                            bc_print_str(" # ");
                        } else {
                            n[j][k] = 100;
                            m2++;
                            bc_print_str(" * ");
                        }
                        break;
                    }
                }
                if (!found) {
                    n[j][k] = 0;
                    bc_print_str("   ");
                }
            }
        }
    }

line_560_new:
    bc_print_ln();
    /* GOSUB 50 inline: calculate influence and update board */
    for (j = 1; j <= 5; j++) {
        for (k = 1; k <= 5; k++) {
            if (n[j][k] > 99) {
                bb = 1;
                if (n[j][k] > 999) bb = 10;
                for (o1 = 1; o1 <= 15; o1 += 2) {
                    n[j + a_data[o1]][k + a_data[o1 + 1]] += bb;
                }
            }
        }
    }

    m2 = 0;
    m3 = 0;

    /* Evaluate and print board again */
    for (j = 0; j <= 6; j++) {
        bc_print_ln();
        for (k = 0; k <= 6; k++) {
            if (j == 0 || j == 6) {
                if (k == 6) {
                    bc_print_num_semi(0);
                    continue;
                }
                bc_print_num_semi((double)k);
                continue;
            }
            if (k == 0 || k == 6) {
                if (j == 6) {
                    bc_print_num_ln(0);
                    break;
                }
                bc_print_num_semi((double)j);
                continue;
            }
            /* GOSUB 300 */
            if (n[j][k] < 3) {
                n[j][k] = 0;
                bc_print_str("   ");
            } else {
                int found = 0;
                for (o1 = 1; o1 <= 18; o1++) {
                    if (n[j][k] == k_data[o1]) {
                        found = 1;
                        if (o1 > 9) {
                            n[j][k] = 1000;
                            m3++;
                            bc_print_str(" # ");
                        } else {
                            n[j][k] = 100;
                            m2++;
                            bc_print_str(" * ");
                        }
                        break;
                    }
                }
                if (!found) {
                    n[j][k] = 0;
                    bc_print_str("   ");
                }
            }
        }
    }

    /* Check for winner */
    if (m2 == 0 && m3 == 0) {
        bc_print_ln();
        bc_print_str_ln("A DRAW");
        goto line_999_new;
    }
    if (m3 == 0) {
        b = 1;
        bc_print_ln();
        bc_print_str("PLAYER"); bc_print_num_semi((double)b);
        bc_print_str_ln("IS THE WINNER");
        goto line_999_new;
    }
    if (m2 == 0) {
        b = 2;
        bc_print_ln();
        bc_print_str("PLAYER"); bc_print_num_semi((double)b);
        bc_print_str_ln("IS THE WINNER");
        goto line_999_new;
    }

    /* Each player adds one piece */
    for (b = 1; b <= 2; b++) {
        bc_print_ln();
        bc_print_ln();
        bc_print_str("PLAYER"); bc_print_num_semi((double)b);
        if (sub_700()) {
            goto line_560_new;
        }
    }

    /* Place the new pieces */
    n[x_arr[1]][y_arr[1]] = 100;
    n[x_arr[2]][y_arr[2]] = 1000;

    goto line_560_new;

line_999_new:
    basic_compat_cleanup();
}

/*
 * RND test mode - outputs N random numbers for comparison testing.
 */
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

    run_game_proper();
    return 0;
}
