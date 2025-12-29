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

/* Global arrays matching BASIC (1-indexed) */
static double aa[11][11];    /* A(10,10) - computer's ship grid */
static double bb[11][11];    /* B(10,10) - player's ship grid */
static double cc[8];         /* C(7) - shot coordinates X */
static double dd[8];         /* D(7) - shot coordinates Y */
static double ee[13];        /* E(12) - hit tracking (turn when hit) */
static double ff[13];        /* F(12) - ship position X */
static double gg[13];        /* G(12) - ship position Y */
static double hh[13];        /* H(12) - ship type at hit location */
static double kk[11][11];    /* K(10,10) - scoring grid for AI */

/* Global variables */
static double z8;
static int w;
static int x_var, y_var;
static int v, v2;
static int c_count;          /* C - turn counter */
static int a_shots;          /* A - number of shots */
static int p3;               /* P3 - blank squares counter */
static int u6;
static int u8;
static int r3, r2;
static int q9;
static char j_str[256];      /* J$ */
static char k_str[256];      /* K$ */

/* DATA values for AI shot pattern */
static const int data_x1[] = {1, -1, 1, 1, 0, -1};
static const int data_y1[] = {1, 1, -3, 1, 2, 1};
static int data_ptr = 0;

/* FNA(K) = (5-K)*3 - 2*INT(K/4) + SGN(K-1) - 1 */
static int fna(int k) {
    return (5 - k) * 3 - 2 * bc_int(k / 4.0) + bc_sgn(k - 1) - 1;
}

/* FNB(K) = K + INT(K/4) - SGN(K-1) */
static int fnb(int k) {
    return k + bc_int(k / 4.0) - bc_sgn(k - 1);
}

/* GOSUB 2910 - Generate random position and direction */
static void sub_2910(void) {
    x_var = bc_int(bc_rnd() * 10 + 1);
    y_var = bc_int(bc_rnd() * 10 + 1);
    v = bc_int(3 * bc_rnd() - 1);
    v2 = bc_int(3 * bc_rnd() - 1);
}

/* Main function */
int main(int argc, char *argv[]) {
    int k, z, z2, z3, z5;
    int r, s, m, n;
    int m2, m3;
    int q;
    int x1, y1;

    /* Check for --rnd-test mode */
    if (argc > 1 && strcmp(argv[1], "--rnd-test") == 0) {
        int count = 10;
        if (argc > 2) {
            count = atoi(argv[2]);
        }
        basic_compat_init(72);
        for (int rr = 0; rr < count; rr++) {
            bc_print_num_ln(bc_rnd());
        }
        basic_compat_cleanup();
        return 0;
    }

    basic_compat_init(72);

    /* Line 1000-1020: Header */
    bc_tab(33);
    bc_print_str_ln("SALVO");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 1050: Initialize z8 */
    z8 = 0;

    /* Line 1060-1090: Initialize E and H arrays */
    for (w = 1; w <= 12; w++) {
        ee[w] = -1;
        hh[w] = -1;
    }

    /* Line 1100-1140: Initialize B array */
    for (x_var = 1; x_var <= 10; x_var++) {
        for (y_var = 1; y_var <= 10; y_var++) {
            bb[x_var][y_var] = 0;
        }
    }

    /* Line 1150-1180: Initialize F and G arrays */
    for (x_var = 1; x_var <= 12; x_var++) {
        ff[x_var] = 0;
        gg[x_var] = 0;
    }

line_1190:
    /* Line 1190-1230: Initialize A array */
    for (x_var = 1; x_var <= 10; x_var++) {
        for (y_var = 1; y_var <= 10; y_var++) {
            aa[x_var][y_var] = 0;
        }
    }

    /* Line 1240-1490: Place computer's ships */
    for (k = 4; k >= 1; k--) {
    line_1260:
        u6 = 0;
        sub_2910();

        /* Line 1290: Check valid direction */
        if (v + v2 + v * v2 == 0) goto line_1260;

        /* Line 1300-1340: Check bounds */
        if (y_var + v * fnb(k) > 10) goto line_1260;
        if (y_var + v * fnb(k) < 1) goto line_1260;
        if (x_var + v2 * fnb(k) > 10) goto line_1260;
        if (x_var + v2 * fnb(k) < 1) goto line_1260;

        u6 = u6 + 1;
        if (u6 > 25) goto line_1190;

        /* Line 1360-1400: Set ship positions in F, G arrays */
        for (z = 0; z <= fnb(k); z++) {
            ff[z + fna(k)] = x_var + v2 * z;
            gg[z + fna(k)] = y_var + v * z;
        }

        /* Line 1400-1450: Check for overlapping ships */
        u8 = fna(k);
        if (u8 > u8 + fnb(k)) goto line_1460;

        for (z2 = u8; z2 <= u8 + fnb(k); z2++) {
            if (u8 < 2) goto line_1450;
            for (z3 = 1; z3 <= u8 - 1; z3++) {
                double dx = ff[z3] - ff[z2];
                double dy = gg[z3] - gg[z2];
                if (bc_sqr(dx * dx + dy * dy) < 3.59) goto line_1260;
            }
        line_1450:;
        }

    line_1460:
        /* Line 1460-1480: Mark ship positions on grid */
        for (z = 0; z <= fnb(k); z++) {
            aa[(int)ff[z + u8]][(int)gg[z + u8]] = 0.5 + bc_sgn(k - 1) * (k - 1.5);
        }
    }

    /* Line 1500-1700: Get player's ship positions */
    bc_print_str_ln("ENTER COORDINATES FOR...");
    bc_print_str_ln("BATTLESHIP");
    for (x_var = 1; x_var <= 5; x_var++) {
        double y_in, z_in;
        y_in = bc_input_num_default();
        z_in = bc_input_num_default();
        bb[(int)y_in][(int)z_in] = 3;
    }

    bc_print_str_ln("CRUISER");
    for (x_var = 1; x_var <= 3; x_var++) {
        double y_in, z_in;
        y_in = bc_input_num_default();
        z_in = bc_input_num_default();
        bb[(int)y_in][(int)z_in] = 2;
    }

    bc_print_str_ln("DESTROYER<A>");
    for (x_var = 1; x_var <= 2; x_var++) {
        double y_in, z_in;
        y_in = bc_input_num_default();
        z_in = bc_input_num_default();
        bb[(int)y_in][(int)z_in] = 1;
    }

    bc_print_str_ln("DESTROYER<B>");
    for (x_var = 1; x_var <= 2; x_var++) {
        double y_in, z_in;
        y_in = bc_input_num_default();
        z_in = bc_input_num_default();
        bb[(int)y_in][(int)z_in] = 0.5;
    }

line_1710:
    /* Line 1710-1880: Ask if player wants to start, check for cheat code */
    bc_print_str("DO YOU WANT TO START");
    strcpy(j_str, bc_input_str_default());

    if (strcmp(j_str, "WHERE ARE YOUR SHIPS?") != 0) goto line_1890;

    /* Easter egg: reveal computer's ship positions */
    bc_print_str_ln("BATTLESHIP");
    for (z = 1; z <= 5; z++) {
        bc_print_num(ff[z]);
        bc_print_num_ln(gg[z]);
    }
    bc_print_str_ln("CRUISER");
    bc_print_num(ff[6]);
    bc_print_num_ln(gg[6]);
    bc_print_num(ff[7]);
    bc_print_num_ln(gg[7]);
    bc_print_num(ff[8]);
    bc_print_num_ln(gg[8]);
    bc_print_str_ln("DESTROYER<A>");
    bc_print_num(ff[9]);
    bc_print_num_ln(gg[9]);
    bc_print_num(ff[10]);
    bc_print_num_ln(gg[10]);
    bc_print_str_ln("DESTROYER<B>");
    bc_print_num(ff[11]);
    bc_print_num_ln(gg[11]);
    bc_print_num(ff[12]);
    bc_print_num_ln(gg[12]);
    goto line_1710;

line_1890:
    c_count = 0;
    bc_print_str("DO YOU WANT TO SEE MY SHOTS");
    strcpy(k_str, bc_input_str_default());
    bc_print_ln();

    if (strcmp(j_str, "YES") != 0) goto line_2620;

    /* Line 1940-2530: Main game loop - player goes first */
line_1950:
    if (strcmp(j_str, "YES") != 0) goto line_1990;
    c_count = c_count + 1;
    bc_print_ln();
    bc_print_str("TURN");
    bc_print_num_ln(c_count);

line_1990:
    /* Count player's remaining shots */
    a_shots = 0;
    for (double ww = 0.5; ww <= 3.0; ww += 0.5) {
        for (x_var = 1; x_var <= 10; x_var++) {
            for (y_var = 1; y_var <= 10; y_var++) {
                if (bb[x_var][y_var] != ww) continue;
                a_shots = a_shots + bc_int(ww + 0.5);
                goto line_2080;
            }
        }
    line_2080:;
    }

    /* Line 2090-2140: Reset shot arrays */
    for (w = 1; w <= 7; w++) {
        cc[w] = 0;
        dd[w] = 0;
        ff[w] = 0;
        gg[w] = 0;
    }

    /* Line 2150-2210: Count blank squares on computer's grid */
    p3 = 0;
    for (x_var = 1; x_var <= 10; x_var++) {
        for (y_var = 1; y_var <= 10; y_var++) {
            if (aa[x_var][y_var] > 10) continue;
            p3 = p3 + 1;
        }
    }

    /* Line 2220: Print shot count */
    bc_print_str("YOU HAVE");
    bc_print_num(a_shots);
    bc_print_str_ln("SHOTS.");

    /* Line 2230-2250: Check if more shots than squares */
    if (p3 >= a_shots) goto line_2260;
    bc_print_str_ln("YOU HAVE MORE SHOTS THAN THERE ARE BLANK SQUARES.");
    goto line_2890;

line_2260:
    if (a_shots != 0) goto line_2290;
    bc_print_str_ln("I HAVE WON.");
    basic_compat_cleanup();
    return 0;

line_2290:
    /* Get player's shots */
    for (w = 1; w <= a_shots; w++) {
    line_2300:
        x_var = (int)bc_input_num_default();
        y_var = (int)bc_input_num_default();

        /* Validate coordinates */
        if (x_var != bc_int(x_var)) goto line_2370;
        if (x_var > 10) goto line_2370;
        if (x_var < 1) goto line_2370;
        if (y_var != bc_int(y_var)) goto line_2370;
        if (y_var > 10) goto line_2370;
        if (y_var >= 1) goto line_2390;

    line_2370:
        bc_print_str_ln("ILLEGAL, ENTER AGAIN.");
        goto line_2300;

    line_2390:
        if (aa[x_var][y_var] > 10) goto line_2440;
        cc[w] = x_var;
        dd[w] = y_var;
    }
    goto line_2460;

line_2440:
    bc_print_str("YOU SHOT THERE BEFORE ON TURN");
    bc_print_num_ln(aa[x_var][y_var] - 10);
    goto line_2300;

line_2460:
    /* Process player's shots */
    for (w = 1; w <= a_shots; w++) {
        double cell = aa[(int)cc[w]][(int)dd[w]];
        if (cell == 3) {
            bc_print_str_ln("YOU HIT MY BATTLESHIP.");
        } else if (cell == 2) {
            bc_print_str_ln("YOU HIT MY CRUISER.");
        } else if (cell == 1) {
            bc_print_str_ln("YOU HIT MY DESTROYER<A>.");
        } else if (cell == 0.5) {
            bc_print_str_ln("YOU HIT MY DESTROYER<B>.");
        }
        /* Mark the cell as hit */
        aa[(int)cc[w]][(int)dd[w]] = 10 + c_count;
    }

line_2620:
    /* Computer's turn */
    a_shots = 0;
    if (strcmp(j_str, "YES") == 0) goto line_2670;
    c_count = c_count + 1;
    bc_print_ln();
    bc_print_str("TURN");
    bc_print_num_ln(c_count);

line_2670:
    a_shots = 0;

    /* Count computer's remaining shots */
    for (double ww = 0.5; ww <= 3.0; ww += 0.5) {
        for (x_var = 1; x_var <= 10; x_var++) {
            for (y_var = 1; y_var <= 10; y_var++) {
                if (aa[x_var][y_var] != ww) continue;
                a_shots = a_shots + bc_int(ww + 0.5);
                goto line_2760;
            }
        }
    line_2760:;
    }

    /* Count blank squares on player's grid */
    p3 = 0;
    for (x_var = 1; x_var <= 10; x_var++) {
        for (y_var = 1; y_var <= 10; y_var++) {
            if (bb[x_var][y_var] > 10) continue;
            p3 = p3 + 1;
        }
    }

    bc_print_str("I HAVE");
    bc_print_num(a_shots);
    bc_print_str_ln("SHOTS.");

    if (p3 > a_shots) goto line_2880;
    bc_print_str_ln("I HAVE MORE SHOTS THAN BLANK SQUARES.");
    goto line_2270;

line_2270:
    bc_print_str_ln("I HAVE WON.");
    basic_compat_cleanup();
    return 0;

line_2880:
    if (a_shots != 0) goto line_2960;

line_2890:
    bc_print_str_ln("YOU HAVE WON.");
    basic_compat_cleanup();
    return 0;

line_2960:
    /* Check if there are any hits to follow up on */
    for (w = 1; w <= 12; w++) {
        if (hh[w] > 0) goto line_3800;
    }

    /* Line 2990-3370: Random shooting mode */
line_3000:
    w = 0;

line_3010:
    r3 = 0;

line_3020:
    sub_2910();
    data_ptr = 0;  /* RESTORE */

line_3040:
    r2 = 0;

line_3050:
    r3 = r3 + 1;
    if (r3 > 100) goto line_3010;

    /* Adjust coordinates if out of bounds */
    if (x_var > 10) goto line_3110;
    if (x_var > 0) goto line_3120;
    x_var = 1 + bc_int(bc_rnd() * 2.5);
    goto line_3120;

line_3110:
    x_var = 10 - bc_int(bc_rnd() * 2.5);

line_3120:
    if (y_var > 10) goto line_3160;
    if (y_var > 0) goto line_3270;
    y_var = 1 + bc_int(bc_rnd() * 2.5);
    goto line_3270;

line_3160:
    y_var = 10 - bc_int(bc_rnd() * 2.5);
    goto line_3270;

line_3180:
    ff[w] = x_var;
    gg[w] = y_var;
    if (w == a_shots) goto line_3380;
    if (r2 == 6) goto line_3020;

    /* Read DATA */
    if (data_ptr < 6) {
        x1 = data_x1[data_ptr];
        y1 = data_y1[data_ptr];
        data_ptr++;
    } else {
        goto line_3020;
    }

    r2 = r2 + 1;
    x_var = x_var + x1;
    y_var = y_var + y1;

line_3270:
    if (x_var > 10) goto line_3210;
    if (x_var < 1) goto line_3210;
    if (y_var > 10) goto line_3210;
    if (y_var < 1) goto line_3210;
    if (bb[x_var][y_var] > 10) goto line_3210;

    /* Check if already shot there this turn */
    for (q9 = 1; q9 <= w; q9++) {
        if ((int)ff[q9] != x_var) goto line_3350;
        if ((int)gg[q9] == y_var) goto line_3210;
    line_3350:;
    }
    w = w + 1;
    goto line_3180;

line_3210:
    if (r2 == 6) goto line_3020;
    if (data_ptr < 6) {
        x1 = data_x1[data_ptr];
        y1 = data_y1[data_ptr];
        data_ptr++;
    } else {
        goto line_3020;
    }
    r2 = r2 + 1;
    x_var = x_var + x1;
    y_var = y_var + y1;
    goto line_3270;

line_3380:
    /* Print shots if requested */
    if (strcmp(k_str, "YES") != 0) goto line_3420;
    for (z5 = 1; z5 <= a_shots; z5++) {
        bc_print_num(ff[z5]);
        bc_print_num_ln(gg[z5]);
    }

line_3420:
    /* Process computer's shots */
    for (w = 1; w <= a_shots; w++) {
        double cell_b = bb[(int)ff[w]][(int)gg[w]];
        int hit = 0;

        if (cell_b == 3) {
            bc_print_str_ln("I HIT YOUR BATTLESHIP");
            hit = 1;
        } else if (cell_b == 2) {
            bc_print_str_ln("I HIT YOUR CRUISER");
            hit = 1;
        } else if (cell_b == 1) {
            bc_print_str_ln("I HIT YOUR DESTROYER<A>");
            hit = 1;
        } else if (cell_b == 0.5) {
            bc_print_str_ln("I HIT YOUR DESTROYER<B>");
            hit = 1;
        }

        if (hit) {
            /* Record hit in E/H arrays */
            int recorded = 0;
            for (q = 1; q <= 12; q++) {
                if (ee[q] != -1) continue;
                ee[q] = 10 + c_count;
                hh[q] = bb[(int)ff[w]][(int)gg[w]];

                /* Check if ship is sunk */
                m3 = 0;
                for (m2 = 1; m2 <= 12; m2++) {
                    if (hh[m2] != hh[q]) continue;
                    m3 = m3 + 1;
                }

                if (m3 == bc_int(hh[q] + 0.5) + 1 + bc_int(bc_int(hh[q] + 0.5) / 3.0)) {
                    /* Ship sunk - clear hit tracking */
                    for (m2 = 1; m2 <= 12; m2++) {
                        if (hh[m2] != hh[q]) continue;
                        ee[m2] = -1;
                        hh[m2] = -1;
                    }
                }
                recorded = 1;
                break;
            }

            if (!recorded) {
                /* Error case - shouldn't happen */
                bc_print_str_ln("PROGRAM ABORT:");
                for (q = 1; q <= 12; q++) {
                    bc_print_str("E(");
                    bc_print_num(q);
                    bc_print_str(") =");
                    bc_print_num_ln(ee[q]);
                    bc_print_str("H(");
                    bc_print_num(q);
                    bc_print_str(") =");
                    bc_print_num_ln(hh[q]);
                }
                basic_compat_cleanup();
                return 1;
            }
        }

        /* Mark the cell as hit */
        bb[(int)ff[w]][(int)gg[w]] = 10 + c_count;
    }
    goto line_1950;

line_3800:
    /* Line 3800-4220: Using E array - smart targeting mode */
    /* Initialize K array */
    for (r = 1; r <= 10; r++) {
        for (s = 1; s <= 10; s++) {
            kk[r][s] = 0;
        }
    }

    /* Calculate target scores */
    for (int u = 1; u <= 12; u++) {
        if (ee[u] < 10) continue;
        for (r = 1; r <= 10; r++) {
            for (s = 1; s <= 10; s++) {
                if (bb[r][s] >= 10) {
                    kk[r][s] = -10000000;
                    continue;
                }
                for (m = bc_sgn(1 - r); m <= bc_sgn(10 - r); m++) {
                    for (n = bc_sgn(1 - s); n <= bc_sgn(10 - s); n++) {
                        if (n + m + n * m == 0) continue;
                        if (bb[r + m][s + n] != ee[u]) continue;
                        kk[r][s] = kk[r][s] + ee[u] - s * bc_int(hh[u] + 0.5);
                    }
                }
            }
        }
    }

    /* Initialize shot positions to diagonal */
    for (r = 1; r <= a_shots; r++) {
        ff[r] = r;
        gg[r] = r;
    }

    /* Find best targets */
    for (r = 1; r <= 10; r++) {
        for (s = 1; s <= 10; s++) {
            /* Find minimum in current selection */
            q9 = 1;
            for (m = 1; m <= a_shots; m++) {
                if (kk[(int)ff[m]][(int)gg[m]] >= kk[(int)ff[q9]][(int)gg[q9]]) continue;
                q9 = m;
            }

            if (r > a_shots) goto line_4140;
            if (r == s) goto line_4210;

        line_4140:
            if (kk[r][s] < kk[(int)ff[q9]][(int)gg[q9]]) goto line_4210;

            /* Check if already in list */
            for (m = 1; m <= a_shots; m++) {
                if ((int)ff[m] != r) continue;
                if ((int)gg[m] == s) goto line_4210;
            }

            ff[q9] = r;
            gg[q9] = s;
        line_4210:;
        }
    }
    goto line_3380;
}
