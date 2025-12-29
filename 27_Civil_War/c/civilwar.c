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

/* Battle data */
static const char *C_names[15] = {
    "", "BULL RUN", "SHILOH", "SEVEN DAYS", "SECOND BULL RUN",
    "ANTIETAM", "FREDERICKSBURG", "MURFREESBORO", "CHANCELLORSVILLE",
    "VICKSBURG", "GETTYSBURG", "CHICKAMAUGA", "CHATTANOOGA",
    "SPOTSYLVANIA", "ATLANTA"
};

static double M1_data[15] = {0, 18000, 40000, 95000, 54000, 40000, 75000, 38000, 32000, 50000, 72500, 66000, 37000, 62000, 65000};
static double M2_data[15] = {0, 18500, 44894, 115000, 63000, 50000, 120000, 45000, 90000, 70000, 85000, 60000, 60000, 110000, 100000};
static double C1_data[15] = {0, 1967, 10699, 20614, 10000, 10000, 5377, 11000, 13000, 12000, 20000, 18000, 36700, 17723, 8500};
static double C2_data[15] = {0, 2708, 13047, 15849, 14000, 12000, 12653, 12000, 17197, 19000, 23000, 16000, 5800, 18000, 3700};
static int M_data[15] = {0, 1, 3, 3, 2, 3, 1, 1, 2, 1, 3, 2, 2, 2, 1};

static int S[5];
static double D_arr[3], F_arr[3], H_arr[3], B_arr[3], O_arr[3];
static int L, W, W0, A, D_val, Y, Y1, Y2, R, U, U2;
static double R1, Q1, M3, M4, P1, P2, T1, T2, R2, Q2;
static double M1, M2, C1, C2, M_val, I1, I2, M5, M6, F1, O, O2, C5, C6, E, E2;
static char X_str[256], B_str[256], C_str[256];

static void gosub_3110(void);
static void gosub_3300(void);
static void print_description(int a);

static void run_game(void) {
    int I, Z, N;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Title */
    bc_tab(26); bc_print_str_ln("CIVIL WAR");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    /* Initialize strategy probabilities */
    S[1] = 25; S[2] = 25; S[3] = 25; S[4] = 25;
    bc_rnd_arg(-1);

    /* Instructions */
    bc_print_ln();
    bc_print_str("DO YOU WANT INSTRUCTIONS? ");
    strcpy(X_str, bc_input_str_default());
    if (strcmp(X_str, "YES") == 0) {
        bc_print_ln(); bc_print_ln(); bc_print_ln(); bc_print_ln();
        bc_print_str_ln("THIS IS A CIVIL WAR SIMULATION.");
        bc_print_str_ln("TO PLAY TYPE A RESPONSE WHEN THE COMPUTER ASKS.");
        bc_print_str_ln("REMEMBER THAT ALL FACTORS ARE INTERRELATED AND THAT YOUR");
        bc_print_str_ln("RESPONSES COULD CHANGE HISTORY.");
        bc_print_ln();
        bc_print_str_ln("THE OBJECT OF THE GAME IS TO WIN AS MANY BATTLES AS POSSIBLE.");
        bc_print_ln();
        bc_print_str_ln("YOUR CHOICES FOR DEFENSIVE STRATEGY ARE:");
        bc_print_str_ln("        (1) ARTILLERY ATTACK");
        bc_print_str_ln("        (2) FORTIFICATION AGAINST FRONTAL ATTACK");
        bc_print_str_ln("        (3) FORTIFICATION AGAINST FLANKING MANEUVERS");
        bc_print_str_ln("        (4) FALLING BACK");
        bc_print_str_ln(" YOUR CHOICES FOR OFFENSIVE STRATEGY ARE:");
        bc_print_str_ln("        (1) ARTILLERY ATTACK");
        bc_print_str_ln("        (2) FRONTAL ATTACK");
        bc_print_str_ln("        (3) FLANKING MANEUVERS");
        bc_print_str_ln("        (4) ENCIRCLEMENT");
        bc_print_str_ln("YOU MAY SURRENDER BY TYPING A '5' FOR YOUR STRATEGY.");
    }

    bc_print_ln(); bc_print_ln(); bc_print_ln();
    bc_print_str("ARE THERE TWO GENERALS PRESENT (ANSWER YES OR NO)? ");
    strcpy(B_str, bc_input_str_default());
    if (strcmp(B_str, "YES") != 0 && strcmp(B_str, "NO") != 0) {
        strcpy(B_str, "NO");
    }
    if (strcmp(B_str, "NO") == 0) {
        bc_print_ln();
        bc_print_str_ln("YOU ARE THE CONFEDERACY.   GOOD LUCK!");
        bc_print_ln();
    }

    D_val = (strcmp(B_str, "YES") == 0) ? 2 : 1;

    bc_print_str_ln("SELECT A BATTLE BY TYPING A NUMBER FROM 1 TO 14 ON");
    bc_print_str_ln("REQUEST.  TYPE ANY OTHER NUMBER TO END THE SIMULATION.");
    bc_print_ln();
    bc_print_str("AFTER REQUESTING A BATTLE, DO YOU WISH BATTLE DESCRIPTIONS (ANSWER YES OR NO)? ");
    strcpy(X_str, bc_input_str_default());

    /* Initialize cumulative stats */
    L = 0; W = 0; R1 = 0; Q1 = 0; M3 = 0; M4 = 0;
    P1 = 0; P2 = 0; T1 = 0; T2 = 0; R2 = 0; Q2 = 0; W0 = 0;
    R = 0;

line_620:
    bc_print_ln(); bc_print_ln(); bc_print_ln();
    bc_print_str("WHICH BATTLE DO YOU WISH TO SIMULATE? ");
    A = (int)bc_input_num_default();

    if (A == 0 && R != 0) goto line_1140;
    if (A <= 0 || A >= 15) goto line_2860;

    strcpy(C_str, C_names[A]);
    M1 = M1_data[A];
    M2 = M2_data[A];
    C1 = C1_data[A];
    C2 = C2_data[A];
    M_val = M_data[A];

    U = 0;
    I1 = 10 + (L - W) * 2;
    I2 = 10 + (W - L) * 2;
    D_arr[1] = 100 * bc_int((M1 * (100 - I1) / 2000) * (1 + (R1 - Q1) / (R1 + 1)) + 0.5);
    D_arr[2] = 100 * bc_int(M2 * (100 - I2) / 2000 + 0.5);
    if (strcmp(B_str, "YES") == 0) {
        D_arr[2] = 100 * bc_int((M2 * (100 - I2) / 2000) * (1 + (R2 - Q2) / (R2 + 1)) + 0.5);
    }
    M5 = bc_int(M1 * (1 + (P1 - T1) / (M3 + 1)));
    M6 = bc_int(M2 * (1 + (P2 - T2) / (M4 + 1)));
    F1 = 5 * M1 / 6;

    bc_print_ln(); bc_print_ln(); bc_print_ln(); bc_print_ln(); bc_print_ln();
    bc_print_str("THIS IS THE BATTLE OF ");
    bc_print_str_ln(C_str);

    if (strcmp(X_str, "YES") == 0) {
        print_description(A);
    }
    goto line_1150;

line_1140:
    bc_print_str(C_str);
    bc_print_str_ln(" INSTANT REPLAY");

line_1150:
    bc_print_ln();
    bc_print_str(" \t\tCONFEDERACY\t UNION\n");
    bc_print_str("MEN\t\t ");
    bc_print_num_semi(M5);
    bc_print_str("\t\t ");
    bc_print_num_ln(M6);
    bc_print_str("MONEY\t\t$");
    bc_print_num_semi(D_arr[1]);
    bc_print_str("\t\t$");
    bc_print_num_ln(D_arr[2]);
    bc_print_str("INFLATION\t ");
    bc_print_num_semi(I1 + 15);
    bc_print_str("%\t\t ");
    bc_print_num_semi(I2);
    bc_print_str_ln("%");
    bc_print_ln();

    for (I = 1; I <= D_val; I++) {
        if (strcmp(B_str, "YES") == 0 && I == 1) {
            bc_print_str("CONFEDERATE GENERAL---");
        }
        bc_print_str_ln("HOW MUCH DO YOU WISH TO SPEND FOR");

line_1270:
        bc_print_str(" - FOOD......? ");
        F_arr[I] = bc_input_num_default();
        if (F_arr[I] < 0) {
            if (R1 == 0) {
                bc_print_str_ln("NO PREVIOUS ENTRIES");
                goto line_1270;
            }
            bc_print_str_ln("ASSUME YOU WANT TO KEEP SAME ALLOCATIONS");
            bc_print_ln();
            goto line_1510;
        }

        bc_print_str(" - SALARIES..? ");
        H_arr[I] = bc_input_num_default();
        if (H_arr[I] < 0) {
            bc_print_str_ln("NEGATIVE VALUES NOT ALLOWED.");
            goto line_1270;
        }

        bc_print_str(" - AMMUNITION? ");
        B_arr[I] = bc_input_num_default();
        if (B_arr[I] < 0) {
            bc_print_str_ln("NEGATIVE VALUES NOT ALLOWED.");
            bc_print_str(" - SALARIES..? ");
            H_arr[I] = bc_input_num_default();
            bc_print_str(" - AMMUNITION? ");
            B_arr[I] = bc_input_num_default();
        }
        bc_print_ln();

        if (F_arr[I] + H_arr[I] + B_arr[I] > D_arr[I]) {
            bc_print_str("THINK AGAIN! YOU HAVE ONLY $");
            bc_print_num_ln(D_arr[I]);
            goto line_1270;
        }

line_1510:
        if (strcmp(B_str, "YES") == 0 && I == 1) {
            bc_print_str("UNION GENERAL---");
        }
    }

    /* Calculate morale */
    for (Z = 1; Z <= D_val; Z++) {
        if (strcmp(B_str, "YES") == 0) {
            if (Z == 1) bc_print_str("CONFEDERATE ");
            else bc_print_str("      UNION ");
        }
        O = ((2 * F_arr[Z] * F_arr[Z] + H_arr[Z] * H_arr[Z]) / (F1 * F1) + 1);
        if (O >= 10) bc_print_str_ln("MORALE IS HIGH");
        else if (O >= 5) bc_print_str_ln("MORALE IS FAIR");
        else bc_print_str_ln("MORALE IS POOR");
        O_arr[Z] = O;
    }

    O2 = (D_val == 2) ? O_arr[2] : O_arr[1];
    O = O_arr[1];

    if (strcmp(B_str, "YES") == 0) bc_print_str("CONFEDERATE GENERAL---");
    if (M_val == 3) bc_print_str_ln("YOU ARE ON THE OFFENSIVE");
    else if (M_val == 1) bc_print_str_ln("YOU ARE ON THE DEFENSIVE");
    else bc_print_str_ln("BOTH SIDES ARE ON THE OFFENSIVE ");
    bc_print_ln();

    /* Get strategies */
    if (strcmp(B_str, "YES") == 0) {
        bc_print_str("CONFEDERATE STRATEGY ? ");
        Y1 = (int)bc_input_num_default();
        if (Y1 == 5) goto line_2830;
        bc_print_str("UNION STRATEGY ? ");
        Y2 = (int)bc_input_num_default();
        if (Y2 == 5) goto line_2850;
        Y = Y1;
    } else {
line_1910:
        bc_print_str("YOUR STRATEGY ? ");
        Y = (int)bc_input_num_default();
        if (bc_abs(Y - 3) >= 3) {
            bc_print_str("STRATEGY ");
            bc_print_num_semi(Y);
            bc_print_str_ln(" NOT ALLOWED.");
            goto line_1910;
        }
        if (Y == 5) goto line_2830;
        gosub_3110();
    }

    /* Calculate casualties */
    bc_print_ln();
    if (D_val == 2) {
        C6 = (2 * C2 / 5) * (1 + 1 / (2 * (bc_abs(Y2 - Y) + 1)));
        C6 = C6 * (1.28 + (5 * M2 / 6) / (B_arr[2] + 1));
        C6 = bc_int(C6 * (1 + 1 / O2) + 0.5);
        E2 = 100 / O2;
        if (bc_int(C6 + E2) >= M6) {
            C6 = bc_int(13 * M6 / 20);
            E2 = 7 * C6 / 13;
            U2 = 1;
        }
    }

    bc_print_ln(); bc_print_ln();
    bc_print_str("\t\t\tCONFEDERACY\tUNION\n");

    C5 = (2 * C1 / 5) * (1 + 1 / (2 * (bc_abs(Y2 - Y) + 1)));
    C5 = bc_int(C5 * (1 + 1 / O) * (1.28 + F1 / (B_arr[1] + 1)) + 0.5);
    E = 100 / O;

    if (C5 + 100 / O >= M1 * (1 + (P1 - T1) / (M3 + 1))) {
        C5 = bc_int(13 * M1 / 20 * (1 + (P1 - T1) / (M3 + 1)));
        E = 7 * C5 / 13;
        U = 1;
    }

    if (D_val == 1) {
        C6 = bc_int(17 * C2 * C1 / (C5 * 20));
        E2 = 5 * O;
    }

    bc_print_str("CASUALTIES\t\t");
    bc_print_num_semi(C5);
    bc_print_str("\t\t");
    bc_print_num_ln(C6);
    bc_print_str("DESERTIONS\t\t");
    bc_print_num_semi(bc_int(E));
    bc_print_str("\t\t");
    bc_print_num_ln(bc_int(E2));
    bc_print_ln();

    if (strcmp(B_str, "YES") == 0) {
        bc_print_str("COMPARED TO THE ACTUAL CASUALTIES AT ");
        bc_print_str_ln(C_str);
        bc_print_str("CONFEDERATE:");
        bc_print_num_semi(bc_int(100 * (C5 / C1) + 0.5));
        bc_print_str_ln("% OF THE ORIGINAL");
        bc_print_str("UNION:      ");
        bc_print_num_semi(bc_int(100 * (C6 / C2) + 0.5));
        bc_print_str_ln("% OF THE ORIGINAL");
        bc_print_ln();

        /* Determine winner */
        if (U == 1 && U2 == 1) goto line_2460;
        if (U == 1) goto line_2420;
        if (U2 == 1) goto line_2440;
        if (C5 + E == C6 + E2) goto line_2460;
        if (C5 + E < C6 + E2) goto line_2440;

line_2420:
        bc_print_str("THE UNION WINS ");
        bc_print_str_ln(C_str);
        if (A != 0) L = L + 1;
        goto line_2680;

line_2440:
        bc_print_str("THE CONFEDERACY WINS ");
        bc_print_str_ln(C_str);
        if (A != 0) W = W + 1;
        goto line_2680;

line_2460:
        bc_print_str_ln("BATTLE OUTCOME UNRESOLVED");
        W0 = W0 + 1;
        goto line_2680;
    } else {
        bc_print_str("YOUR CASUALTIES WERE ");
        bc_print_num_semi(bc_int(100 * (C5 / C1) + 0.5));
        bc_print_str("% OF THE ACTUAL CASUALTIES AT ");
        bc_print_str_ln(C_str);
        bc_print_ln();

        if (U == 1 || C5 + E >= 17 * C2 * C1 / (C5 * 20) + 5 * O) {
            bc_print_str("YOU LOSE ");
            bc_print_str_ln(C_str);
            if (A != 0) L = L + 1;
        } else {
            bc_print_str("YOU WIN ");
            bc_print_str_ln(C_str);
            if (A != 0) W = W + 1;
        }
    }

line_2680:
    if (A != 0) {
        T1 = T1 + C5 + E;
        T2 = T2 + C6 + E2;
        P1 = P1 + C1;
        P2 = P2 + C2;
        Q1 = Q1 + (F_arr[1] + H_arr[1] + B_arr[1]);
        Q2 = Q2 + (F_arr[2] + H_arr[2] + B_arr[2]);
        R1 = R1 + M1 * (100 - I1) / 20;
        R2 = R2 + M2 * (100 - I2) / 20;
        M3 = M3 + M1;
        M4 = M4 + M2;
        gosub_3300();
    }

    U = 0; U2 = 0;
    R = A;
    bc_print_str_ln("---------------");
    goto line_620;

line_2830:
    bc_print_str_ln("THE CONFEDERACY HAS SURRENDERED");
    goto line_2860;

line_2850:
    bc_print_str_ln("THE UNION HAS SURRENDERED.");

line_2860:
    bc_print_ln(); bc_print_ln(); bc_print_ln();
    bc_print_str("THE CONFEDERACY HAS WON ");
    bc_print_num_semi(W);
    bc_print_str(" BATTLES AND LOST ");
    bc_print_num_ln(L);

    if (W > L && Y != 5) {
        bc_print_str_ln("THE CONFEDERACY HAS WON THE WAR");
    } else {
        bc_print_str_ln("THE UNION HAS WON THE WAR");
    }
    bc_print_ln();

    if (R1 != 0) {
        bc_print_str("FOR THE ");
        bc_print_num_semi(W + L + W0);
        bc_print_str_ln(" BATTLES FOUGHT (EXCLUDING RERUNS)");
        bc_print_str("\t\t\tCONFEDERACY\t UNION\n");
        bc_print_str("HISTORICAL LOSSES\t");
        bc_print_num_semi(bc_int(P1 + 0.5));
        bc_print_str("\t\t");
        bc_print_num_ln(bc_int(P2 + 0.5));
        bc_print_str("SIMULATED LOSSES\t");
        bc_print_num_semi(bc_int(T1 + 0.5));
        bc_print_str("\t\t");
        bc_print_num_ln(bc_int(T2 + 0.5));
        bc_print_ln();
        bc_print_str("    % OF ORIGINAL\t");
        bc_print_num_semi(bc_int(100 * (T1 / P1) + 0.5));
        bc_print_str("\t\t");
        bc_print_num_ln(bc_int(100 * (T2 / P2) + 0.5));
    }

    basic_compat_cleanup();
}

static void gosub_3110(void) {
    int I, S0;
    double R_val;

    bc_print_str("UNION STRATEGY IS ");

    if (A == 0) {
        bc_print_str("? ");
        Y2 = (int)bc_input_num_default();
        if (Y2 <= 0 || Y2 >= 5) {
            bc_print_str_ln("ENTER 1 , 2 ,3 , OR 4 (USUALLY PREVIOUS UNION STRATEGY)");
            bc_print_str("? ");
            Y2 = (int)bc_input_num_default();
        }
        return;
    }

    S0 = 0;
    R_val = 100 * bc_rnd_arg(0);
    for (I = 1; I <= 4; I++) {
        S0 = S0 + S[I];
        if (R_val < S0) {
            Y2 = I;
            bc_print_num_ln(Y2);
            return;
        }
    }
    Y2 = 4;
    bc_print_num_ln(Y2);
}

static void gosub_3300(void) {
    int I, S_val, S0;

    S_val = 3;
    S0 = 0;
    for (I = 1; I <= 4; I++) {
        if (S[I] > 5) {
            S[I] = S[I] - S_val;
            S0 = S0 + S_val;
        }
    }
    S[Y] = S[Y] + S0;
}

static void print_description(int a) {
    switch (a) {
        case 1:
            bc_print_str_ln("JULY 21, 1861.  GEN. BEAUREGARD, COMMANDING THE SOUTH, MET");
            bc_print_str_ln("UNION FORCES WITH GEN. MCDOWELL IN A PREMATURE BATTLE AT");
            bc_print_str_ln("BULL RUN. GEN. JACKSON HELPED PUSH BACK THE UNION ATTACK.");
            break;
        case 2:
            bc_print_str_ln("APRIL 6-7, 1862.  THE CONFEDERATE SURPRISE ATTACK AT");
            bc_print_str_ln("SHILOH FAILED DUE TO POOR ORGANIZATION.");
            break;
        case 3:
            bc_print_str_ln("JUNE 25-JULY 1, 1862.  GENERAL LEE (CSA) UPHELD THE");
            bc_print_str_ln("OFFENSIVE THROUGHOUT THE BATTLE AND FORCED GEN. MCCLELLAN");
            bc_print_str_ln("AND THE UNION FORCES AWAY FROM RICHMOND.");
            break;
        case 4:
            bc_print_str_ln("AUG 29-30, 1862.  THE COMBINED CONFEDERATE FORCES UNDER LEE");
            bc_print_str_ln("AND JACKSON DROVE THE UNION FORCES BACK INTO WASHINGTON.");
            break;
        case 5:
            bc_print_str_ln("SEPT 17, 1862.  THE SOUTH FAILED TO INCORPORATE MARYLAND");
            bc_print_str_ln("INTO THE CONFEDERACY.");
            break;
        case 6:
            bc_print_str_ln("DEC 13, 1862.  THE CONFEDERACY UNDER LEE SUCCESSFULLY");
            bc_print_str_ln("REPULSED AN ATTACK BY THE UNION UNDER GEN. BURNSIDE.");
            break;
        case 7:
            bc_print_str_ln("DEC 31, 1862.  THE SOUTH UNDER GEN. BRAGG WON A CLOSE BATTLE.");
            break;
        case 8:
            bc_print_str_ln("MAY 1-6, 1863.  THE SOUTH HAD A COSTLY VICTORY AND LOST");
            bc_print_str_ln("ONE OF THEIR OUTSTANDING GENERALS, 'STONEWALL' JACKSON.");
            break;
        case 9:
            bc_print_str_ln("JULY 4, 1863.  VICKSBURG WAS A COSTLY DEFEAT FOR THE SOUTH");
            bc_print_str_ln("BECAUSE IT GAVE THE UNION ACCESS TO THE MISSISSIPPI.");
            break;
        case 10:
            bc_print_str_ln("JULY 1-3, 1863.  A SOUTHERN MISTAKE BY GEN. LEE AT GETTYSBURG");
            bc_print_str_ln("COST THEM ONE OF THE MOST CRUCIAL BATTLES OF THE WAR.");
            break;
        case 11:
            bc_print_str_ln("SEPT. 15, 1863. CONFUSION IN A FOREST NEAR CHICKAMAUGA LED");
            bc_print_str_ln("TO A COSTLY SOUTHERN VICTORY.");
            break;
        case 12:
            bc_print_str_ln("NOV. 25, 1863. AFTER THE SOUTH HAD SIEGED GEN. ROSENCRANS'");
            bc_print_str_ln("ARMY FOR THREE MONTHS, GEN. GRANT BROKE THE SIEGE.");
            break;
        case 13:
            bc_print_str_ln("MAY 5, 1864.  GRANT'S PLAN TO KEEP LEE ISOLATED BEGAN TO");
            bc_print_str_ln("FAIL HERE, AND CONTINUED AT COLD HARBOR AND PETERSBURG.");
            break;
        case 14:
            bc_print_str_ln("AUGUST, 1864.  SHERMAN AND THREE VETERAN ARMIES CONVERGED");
            bc_print_str_ln("ON ATLANTA AND DEALT THE DEATH BLOW TO THE CONFEDERACY.");
            break;
    }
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
