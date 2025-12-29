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

static int P[16][13], Q_arr[16], C_deck[53], D_deck[53], T_arr[9], B[16], R[16];
static double S[8], Z_bets[8];
static int N, C_idx, D_idx, X, I, J, H, H1, D1, I1, L1, L2;
static double Q_val, AA, AB, AC;
static char D_str[64], I_str[16], H_str[256];
static char Z_str[32] = "LOSES PUSHES WINS ";

/* Forward declarations */
static void gosub_100(void);  /* Get a card */
static void gosub_300(void);  /* Evaluate hand I */
static void gosub_500(void);  /* Add card X to total Q */
static void gosub_700(void);  /* Print card */
static void gosub_750(void);  /* Alt print card */
static void gosub_800(void);  /* Play out a hand */
static void gosub_1100(void); /* Add card to row I */
static void gosub_1200(void); /* Discard row I */
static void gosub_1300(void); /* Print total of hand I */
static void gosub_1320(void); /* Print total (alternate entry) */
static void gosub_1410(void); /* Read reply */
static void gosub_3400(void); /* AA = AA + 11*(AA>=22) */
static void gosub_3410(void); /* AB = AB + 11*(AB>=22) */
static void gosub_3420(void); /* AC = AC + 11*(AC>=22) */

static void run_game(void) {
    int Q2, X1, Q1, C1, C2, C3;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-6: Title */
    bc_tab(31); bc_print_str_ln("BLACK JACK");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 1520-1530: Initialize strings */
    strcpy(D_str, "N A  2  3  4  5  6  7N 8  9 10  J  Q  K");
    strcpy(I_str, "H,S,D,/,");

    /* Lines 1540-1580: Initialize discard pile */
    for (I = 1; I <= 13; I++) {
        for (J = 4 * I - 3; J <= 4 * I; J++) {
            D_deck[J] = I;
        }
    }

    D_idx = 52;
    C_idx = 53;

    /* Lines 1610-1750: Instructions */
    bc_print_str("DO YOU WANT INSTRUCTIONS? ");
    strcpy(H_str, bc_input_str_default());
    if (H_str[0] == 'N' || H_str[0] == 'n') goto line_1760;

    bc_print_str_ln("THIS IS THE GAME OF 21. AS MANY AS 7 PLAYERS MAY PLAY THE");
    bc_print_str_ln("GAME. ON EACH DEAL, BETS WILL BE ASKED FOR, AND THE");
    bc_print_str_ln("PLAYERS' BETS SHOULD BE TYPED IN. THE CARDS WILL THEN BE");
    bc_print_str_ln("DEALT, AND EACH PLAYER IN TURN PLAYS HIS HAND. THE");
    bc_print_str_ln("FIRST RESPONSE SHOULD BE EITHER 'D', INDICATING THAT THE");
    bc_print_str_ln("PLAYER IS DOUBLING DOWN, 'S', INDICATING THAT HE IS");
    bc_print_str_ln("STANDING, 'H', INDICATING HE WANTS ANOTHER CARD, OR '/',");
    bc_print_str_ln("INDICATING THAT HE WANTS TO SPLIT HIS CARDS. AFTER THE");
    bc_print_str_ln("INITIAL RESPONSE, ALL FURTHER RESPONSES SHOULD BE 'S' OR");
    bc_print_str_ln("'H', UNLESS THE CARDS WERE SPLIT, IN WHICH CASE DOUBLING");
    bc_print_str_ln("DOWN IS AGAIN PERMITTED. IN ORDER TO COLLECT FOR");
    bc_print_str_ln("BLACKJACK, THE INITIAL RESPONSE SHOULD BE 'S'.");

line_1760:
    bc_print_str("NUMBER OF PLAYERS? ");
    N = (int)bc_input_num_default();
    bc_print_ln();

    if (N < 1 || N > 7 || N > bc_int(N)) goto line_1760;

    /* Line 1790 */
    for (I = 1; I <= 8; I++) T_arr[I] = 0;

line_1810:
    D1 = N + 1;
    if (2 * D1 + C_idx >= 52) {
        /* Reshuffle - inline gosub 120 */
        bc_print_str_ln("RESHUFFLING");
        for (; D_idx >= 1; D_idx--) {
            C_idx = C_idx - 1;
            C_deck[C_idx] = D_deck[D_idx];
        }
        D_idx = 0;
        for (C1 = 52; C1 >= C_idx; C1--) {
            C2 = bc_int(bc_rnd() * (C1 - C_idx + 1)) + C_idx;
            C3 = C_deck[C2];
            C_deck[C2] = C_deck[C1];
            C_deck[C1] = C3;
        }
    }

    if (C_idx == 2) C_idx = C_idx - 1;

    /* Lines 1830-1870: Initialize for hand */
    for (I = 1; I <= N; I++) Z_bets[I] = 0;
    for (I = 1; I <= 15; I++) B[I] = 0;
    for (I = 1; I <= 15; I++) Q_arr[I] = 0;
    for (I = 1; I <= 7; I++) S[I] = 0;
    for (I = 1; I <= 15; I++) R[I] = 0;

line_1880:
    /* Lines 1880-1930: Get bets */
    bc_print_str_ln("BETS:");
    for (I = 1; I <= N; I++) {
        bc_print_str("#");
        bc_print_num_semi(I);
        bc_print_str("? ");
        Z_bets[I] = bc_input_num_default();
    }

    for (I = 1; I <= N; I++) {
        if (Z_bets[I] <= 0 || Z_bets[I] > 500) goto line_1880;
        B[I] = (int)Z_bets[I];
    }

    /* Lines 1940-1980: Print header */
    bc_print_str("PLAYER");
    for (I = 1; I <= N; I++) {
        bc_print_num_semi(I);
        bc_print_str("   ");
    }
    bc_print_str_ln("DEALER");

    /* Lines 1990-2070: Deal cards */
    for (J = 1; J <= 2; J++) {
        bc_tab(5);
        for (I = 1; I <= D1; I++) {
            gosub_100();
            P[I][J] = X;
            if (J == 1 || I <= N) gosub_750();
        }
        bc_print_ln();
    }

    /* Lines 2080-2100 */
    for (I = 1; I <= D1; I++) {
        R[I] = 2;
    }

    /* Lines 2110-2230: Insurance */
    if (P[D1][1] > 1) goto line_2240;

    bc_print_str("ANY INSURANCE? ");
    strcpy(H_str, bc_input_str_default());
    if (H_str[0] != 'Y' && H_str[0] != 'y') goto line_2240;

    bc_print_str_ln("INSURANCE BETS");
    for (I = 1; I <= N; I++) {
        bc_print_str("#");
        bc_print_num_semi(I);
        bc_print_str("? ");
        Z_bets[I] = bc_input_num_default();
    }

    for (I = 1; I <= N; I++) {
        if (Z_bets[I] < 0 || Z_bets[I] > B[I] / 2.0) {
            bc_print_str_ln("INSURANCE BETS");
            for (I = 1; I <= N; I++) {
                bc_print_str("#");
                bc_print_num_semi(I);
                bc_print_str("? ");
                Z_bets[I] = bc_input_num_default();
            }
            I = 0;  /* Restart check */
        }
    }

    for (I = 1; I <= N; I++) {
        S[I] = Z_bets[I] * (3 * (P[D1][2] >= 10 ? -1 : 0) - 1);
    }

line_2240:
    /* Lines 2240-2310: Test for dealer blackjack */
    L1 = 1; L2 = 1;
    if (P[D1][1] == 1 && P[D1][2] > 9) { L1 = 0; L2 = 0; }
    if (P[D1][2] == 1 && P[D1][1] > 9) { L1 = 0; L2 = 0; }
    if (L1 != 0 || L2 != 0) goto line_2320;

    bc_print_ln();
    bc_print_str("DEALER HAS A");
    bc_print_str(bc_mid(D_str, 3 * P[D1][2] - 2, 3));
    bc_print_str(" IN THE HOLE ");
    bc_print_str_ln("FOR BLACKJACK");

    for (I = 1; I <= D1; I++) {
        gosub_300();
    }
    goto line_3140;

line_2320:
    /* No dealer blackjack */
    if (P[D1][1] > 1 && P[D1][1] < 10) goto line_2350;
    bc_print_ln();
    bc_print_str_ln("NO DEALER BLACKJACK.");

line_2350:
    /* Play the hands */
    for (I = 1; I <= N; I++) {
        bc_print_str("PLAYER");
        bc_print_num_semi(I);

line_2370:
        H1 = 7;
        gosub_1410();

        switch (H) {
            case 1: goto line_2550;  /* Hit */
            case 2: goto line_2410;  /* Stand */
            case 3: goto line_2510;  /* Double */
            case 4: goto line_2600;  /* Split */
        }

line_2410:
        /* Player stands */
        gosub_300();
        if (Q_arr[I] != 21) goto line_2490;
        bc_print_str_ln("BLACKJACK");
        S[I] = S[I] + 1.5 * B[I];
        B[I] = 0;
        gosub_1200();
        goto line_2900;

line_2490:
        gosub_1320();
        goto line_2900;

line_2510:
        /* Double down */
        gosub_300();
        /* gosub 860 inline */
        gosub_100();
        B[I] = B[I] * 2;
        bc_print_str("RECEIVED A");
        gosub_700();
        gosub_1100();
        if (Q_val > 0) gosub_1300();
        goto line_2900;

line_2550:
        /* Hit */
        gosub_300();
        H1 = 3;

line_2580:
        gosub_100();
        bc_print_str("RECEIVED A");
        gosub_700();
        gosub_1100();
        if (Q_val < 0) goto line_2900;
        bc_print_str("HIT");
        H1 = 3;
        gosub_1410();
        if (H == 1) goto line_2580;
        gosub_1320();
        goto line_2900;

line_2600:
        /* Split */
        L1 = P[I][1]; if (P[I][1] > 10) L1 = 10;
        L2 = P[I][2]; if (P[I][2] > 10) L2 = 10;
        if (L1 == L2) goto line_2640;
        bc_print_str_ln("SPLITTING NOT ALLOWED.");
        goto line_2370;

line_2640:
        /* Play split */
        I1 = I + D1;
        R[I1] = 2;
        P[I1][1] = P[I][2];
        B[I + D1] = B[I];

        gosub_100();
        bc_print_str("FIRST HAND RECEIVES A");
        gosub_700();
        P[I][2] = X;
        gosub_300();
        bc_print_ln();

        gosub_100();
        bc_print_str("SECOND HAND RECEIVES A");
        I = I1;
        gosub_700();
        P[I][2] = X;
        gosub_300();
        bc_print_ln();

        I = I1 - D1;
        if (P[I][1] == 1) goto line_2900;

        /* Play the two hands */
        bc_print_str("HAND");
        bc_print_num_semi(1 - (I > D1 ? 1 : 0));
        gosub_800();
        I = I + D1;
        if (I == I1) {
            bc_print_str("HAND");
            bc_print_num_semi(1 - (I > D1 ? 1 : 0));
            gosub_800();
        }
        I = I1 - D1;

line_2900:
        ; /* Next player */
    }

    I = D1;
    gosub_300();

    /* Test for playing dealer's hand */
    int need_dealer = 0;
    for (I = 1; I <= N; I++) {
        if (R[I] > 0 || R[I + D1] > 0) {
            need_dealer = 1;
            break;
        }
    }

    if (!need_dealer) {
        bc_print_str("DEALER HAD A");
        X = P[D1][2];
        gosub_700();
        bc_print_str_ln(" CONCEALED.");
        goto line_3140;
    }

    bc_print_str("DEALER HAS A");
    bc_print_str(bc_mid(D_str, 3 * P[D1][2] - 2, 3));
    bc_print_str(" CONCEALED ");

    I = D1;
    AA = Q_arr[I];
    gosub_3400();
    bc_print_str("FOR A TOTAL OF");
    bc_print_num_ln(AA);

    if (AA > 16) goto line_3130;

    bc_print_str("DRAWS");

line_3060:
    gosub_100();
    gosub_750();
    gosub_1100();
    AA = Q_val;
    gosub_3400();
    if (Q_val > 0 && AA < 17) goto line_3060;

    Q_arr[I] = (int)(Q_val - (Q_val < 0 ? 1 : 0) / 2.0);
    if (Q_val < 0) goto line_3140;
    AA = Q_val;
    gosub_3400();
    bc_print_str("---TOTAL IS");
    bc_print_num_ln(AA);

line_3130:
    bc_print_ln();

line_3140:
    /* Tally results */
    bc_print_ln();
    for (I = 1; I <= N; I++) {
        AA = Q_arr[I]; gosub_3400();
        AB = Q_arr[I + D1]; gosub_3410();
        AC = Q_arr[D1]; gosub_3420();
        S[I] = S[I] + B[I] * bc_sgn(AA - AC) + B[I + D1] * bc_sgn(AB - AC);
        B[I + D1] = 0;

        bc_print_str("PLAYER");
        bc_print_num_semi(I);
        int idx = (int)(bc_sgn(S[I]) * 6 + 7);
        char temp[7];
        strncpy(temp, Z_str + idx - 1, 6);
        temp[6] = '\0';
        bc_print_str(temp);
        bc_print_str(" ");

        if (S[I] != 0) {
            bc_print_num_semi(bc_abs(S[I]));
        } else {
            bc_print_str("      ");
        }

        T_arr[I] = T_arr[I] + (int)S[I];
        bc_print_str("TOTAL=");
        bc_print_num_ln(T_arr[I]);

        gosub_1200();
        T_arr[D1] = T_arr[D1] - (int)S[I];
        I = I + D1;
        gosub_1200();
        I = I - D1;
    }

    bc_print_str("DEALER'S TOTAL=");
    bc_print_num_ln(T_arr[D1]);
    bc_print_ln();

    I = D1;
    gosub_1200();
    goto line_1810;

    basic_compat_cleanup();
}

static void gosub_100(void) {
    int C1, C2, C3;
    if (C_idx < 51) goto line_230;

    bc_print_str_ln("RESHUFFLING");
    for (; D_idx >= 1; D_idx--) {
        C_idx = C_idx - 1;
        C_deck[C_idx] = D_deck[D_idx];
    }
    D_idx = 0;

    for (C1 = 52; C1 >= C_idx; C1--) {
        C2 = bc_int(bc_rnd() * (C1 - C_idx + 1)) + C_idx;
        C3 = C_deck[C2];
        C_deck[C2] = C_deck[C1];
        C_deck[C1] = C3;
    }

line_230:
    X = C_deck[C_idx];
    C_idx = C_idx + 1;
}

static void gosub_300(void) {
    int Q2;
    Q_val = 0;
    for (Q2 = 1; Q2 <= R[I]; Q2++) {
        X = P[I][Q2];
        gosub_500();
    }
    Q_arr[I] = (int)Q_val;
}

static void gosub_500(void) {
    int X1, Q1;
    X1 = X;
    if (X1 > 10) X1 = 10;
    Q1 = (int)Q_val + X1;

    if (Q_val >= 11) goto line_590;
    if (X > 1) goto line_570;
    Q_val = Q_val + 11;
    return;

line_570:
    Q_val = Q1 - 11 * (Q1 >= 11 ? 1 : 0);
    return;

line_590:
    Q_val = Q1 - ((Q_val <= 21 && Q1 > 21) ? 1 : 0);
    if (Q_val < 33) return;
    Q_val = -1;
}

static void gosub_700(void) {
    bc_print_str(bc_mid(D_str, 3 * X - 2, 3));
    bc_print_str("  ");
}

static void gosub_750(void) {
    bc_print_str(" ");
    bc_print_str(bc_mid(D_str, 3 * X - 1, 2));
    bc_print_str("   ");
}

static void gosub_800(void) {
    H1 = 5;
    gosub_1410();
    H1 = 3;

    switch (H) {
        case 1:  /* Hit */
            gosub_100();
            bc_print_str("RECEIVED A");
            gosub_700();
            gosub_1100();
            if (Q_val < 0) {
                gosub_1320();
                return;
            }
            bc_print_str("HIT");
            goto line_830_loop;
        case 2:  /* Stand */
            gosub_1320();
            return;
        case 3:  /* Double */
            gosub_100();
            B[I] = B[I] * 2;
            bc_print_str("RECEIVED A");
            gosub_700();
            gosub_1100();
            if (Q_val > 0) gosub_1300();
            return;
    }
    return;

line_830_loop:
    H1 = 3;
    gosub_1410();
    if (H == 1) {
        gosub_100();
        bc_print_str("RECEIVED A");
        gosub_700();
        gosub_1100();
        if (Q_val < 0) {
            gosub_1320();
            return;
        }
        bc_print_str("HIT");
        goto line_830_loop;
    }
    gosub_1320();
}

static void gosub_1100(void) {
    R[I] = R[I] + 1;
    P[I][R[I]] = X;
    Q_val = Q_arr[I];
    gosub_500();
    Q_arr[I] = (int)Q_val;
    if (Q_val >= 0) return;
    bc_print_str_ln("...BUSTED");
    gosub_1200();
}

static void gosub_1200(void) {
    while (R[I] != 0) {
        D_idx = D_idx + 1;
        D_deck[D_idx] = P[I][R[I]];
        R[I] = R[I] - 1;
    }
}

static void gosub_1300(void) {
    bc_print_ln();
    AA = Q_arr[I];
    gosub_3400();
    bc_print_str("TOTAL IS");
    bc_print_num_ln(AA);
}

static void gosub_1320(void) {
    AA = Q_arr[I];
    gosub_3400();
    bc_print_str("TOTAL IS");
    bc_print_num_ln(AA);
}

static void gosub_1410(void) {
    bc_print_str("? ");
    strcpy(H_str, bc_input_str_default());
    if (strlen(H_str) == 0) H_str[0] = ' ';
    H_str[1] = '\0';

    for (H = 1; H <= H1; H += 2) {
        if (H_str[0] == I_str[H - 1]) {
            H = (H + 1) / 2;
            return;
        }
    }

    bc_print_str("TYPE ");
    char temp[8];
    strncpy(temp, I_str, H1 - 1);
    temp[H1 - 1] = '\0';
    bc_print_str(temp);
    bc_print_str(" OR ");
    strncpy(temp, I_str + H1 - 1, 2);
    temp[2] = '\0';
    bc_print_str(temp);
    bc_print_str(" PLEASE");
    gosub_1410();
}

static void gosub_3400(void) {
    AA = AA + 11 * (AA >= 22 ? 1 : 0);
}

static void gosub_3410(void) {
    AB = AB + 11 * (AB >= 22 ? 1 : 0);
}

static void gosub_3420(void) {
    AC = AC + 11 * (AC >= 22 ? 1 : 0);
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
