/*
 * Super Star Trek - C Port
 * Original by Mike Mayfield, modified by Dave Ahl, further modified by Bob Leedom
 * Converted to Microsoft 8K BASIC by John Gorders (3/16/78)
 * From "BASIC Computer Games" by David Ahl (1978)
 *
 * Simulation of a mission of the Starship Enterprise.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basic_compat.h"

/* Constants */
#define Z_STR "                         "

/* Galaxy and game state */
static double G[9][9];     /* Galaxy map */
static double C[10][3];    /* Course directions */
static double K[4][4];     /* Klingon positions and energy */
static double N_arr[4];    /* Temp array for LRS */
static double Z[9][9];     /* Scanned galaxy map */
static double D[9];        /* Device damage */

/* Game variables */
static double T;           /* Current stardate */
static double T0;          /* Initial stardate */
static int T9;             /* Time limit */
static int D0;             /* Docked flag */
static double E;           /* Energy */
static double E0;          /* Initial energy */
static double P_torp;      /* Photon torpedoes */
static double P0;          /* Initial torpedoes */
static double S9;          /* Klingon starting energy */
static double S;           /* Shield energy */
static int B9;             /* Total starbases */
static int K9;             /* Total Klingons */
static int K7;             /* Initial Klingons */
static char X_str[256];    /* Temp string */
static char X0_str[10];    /* " IS " or " ARE " */

/* Current position */
static int Q1, Q2;         /* Current quadrant */
static double S1, S2;      /* Current sector */
static double B4, B5;      /* Starbase position */

/* Quadrant state */
static int K3;             /* Klingons in quadrant */
static int B3;             /* Starbases in quadrant */
static int S3;             /* Stars in quadrant */
static int G5;             /* Galaxy map flag */
static double D4;          /* Repair time modifier */

/* Quadrant string representation (192 chars = 8 rows * 24 chars) */
static char Q_str[200];

/* Device names */
static char G2_str[256];   /* Device/quadrant name buffer */

/* Command string */
static char A1_str[30] = "NAVSRSLRSPHATORSHEDAMCOMXXX";

/* Forward declarations for subroutines */
static void gosub_6000(void);  /* Klingons shooting */
static void gosub_6430(void);  /* Short range scan and docking */
static void gosub_8590(void);  /* Find empty place in quadrant */
static void gosub_8670(void);  /* Insert in quadrant string */
static void gosub_8790(void);  /* Print device name */
static void gosub_8830(void);  /* String comparison in quadrant */
static void gosub_9030(void);  /* Quadrant name */
static void gosub_3910(void);  /* Maneuver energy */

/* Subroutine variables */
static double R1, R2;      /* Random position */
static char A_str[10];     /* String to insert */
static double Z1, Z2;      /* Position for insert/compare */
static int Z3;             /* Comparison result */
static int S8;             /* String position */
static int Z4, Z5;         /* Quadrant coordinates for name */
static double N_moves_g;   /* Navigation moves (for gosub_3910) */

/* FND function - distance to Klingon */
static double FND(int i) {
    return bc_sqr((K[i][1] - S1) * (K[i][1] - S1) + (K[i][2] - S2) * (K[i][2] - S2));
}

/* FNR function - random integer 1-8 */
static int FNR(void) {
    return bc_int(bc_rnd() * 7.98 + 1.01);
}

static void run_game(void);

/* Main entry point */
int main(int argc, char *argv[]) {
    if (argc >= 3 && strcmp(argv[1], "--rnd-test") == 0) {
        int count = atoi(argv[2]);
        if (count > 0) {
            basic_compat_init(72);
            for (int i = 0; i < count; i++) {
                bc_print_num_ln(bc_rnd());
            }
            basic_compat_cleanup();
            return 0;
        }
    }
    run_game();
    return 0;
}

static void run_game(void) {
    int I, J, L;
    double R1_temp;
    char C_str[10];
    char O1_str[64];
    double C1, W1, N_moves;
    double X1, X2, X, Y;
    double D1, D6;
    int Q4, Q5;
    double T8_time;
    int X5;
    double H1, H;
    int X3, Y3;
    char input_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

line_10:
    /* Lines 220-227: Title screen */
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("                                    ,------*------,");
    bc_print_str_ln("                    ,-------------   '---  ------'");
    bc_print_str_ln("                     '-------- --'      / /");
    bc_print_str_ln("                         ,---' '-------/ /--,");
    bc_print_str_ln("                          '----------------'");
    bc_print_ln();
    bc_print_str_ln("                    THE USS ENTERPRISE --- NCC-1701");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 270: Z$ = 25 spaces */
    /* Line 330: DIM arrays - already done statically */

    /* Line 370: Initialize game */
    T = bc_int(bc_rnd() * 20 + 20) * 100;
    T0 = T;
    T9 = 25 + bc_int(bc_rnd() * 10);
    D0 = 0;
    E = 3000;
    E0 = E;

    /* Line 440 */
    P_torp = 10;
    P0 = P_torp;
    S9 = 200;
    S = 0;
    B9 = 2;
    K9 = 0;
    strcpy(X_str, "");
    strcpy(X0_str, " IS ");

    /* Lines 480-490: Initialize Enterprise position */
    Q1 = FNR();
    Q2 = FNR();
    S1 = FNR();
    S2 = FNR();

    /* Lines 530-600: Initialize course directions */
    for (I = 1; I <= 9; I++) {
        C[I][1] = 0;
        C[I][2] = 0;
    }
    C[3][1] = -1; C[2][1] = -1; C[4][1] = -1;
    C[4][2] = -1; C[5][2] = -1; C[6][2] = -1;
    C[1][2] = 1; C[2][2] = 1;
    C[6][1] = 1; C[7][1] = 1; C[8][1] = 1;
    C[8][2] = 1; C[9][2] = 1;

    /* Line 670: Initialize device damage */
    for (I = 1; I <= 8; I++) {
        D[I] = 0;
    }

    /* Lines 810-1040: Setup galaxy */
    for (I = 1; I <= 8; I++) {
        for (J = 1; J <= 8; J++) {
            K3 = 0;
            Z[I][J] = 0;
            R1_temp = bc_rnd();
            if (R1_temp > 0.98) {
                K3 = 3;
                K9 = K9 + 3;
                goto line_980;
            }
            if (R1_temp > 0.95) {
                K3 = 2;
                K9 = K9 + 2;
                goto line_980;
            }
            if (R1_temp > 0.80) {
                K3 = 1;
                K9 = K9 + 1;
            }
line_980:
            B3 = 0;
            if (bc_rnd() > 0.96) {
                B3 = 1;
                B9 = B9 + 1;
            }
            G[I][J] = K3 * 100 + B3 * 10 + FNR();
        }
    }

    if (K9 > T9) T9 = K9 + 1;

    /* Lines 1100-1160: Ensure at least one starbase */
    if (B9 != 0) goto line_1200;
    if (G[Q1][Q2] < 200) {
        G[Q1][Q2] = G[Q1][Q2] + 120;
        K9 = K9 + 1;
    }
    B9 = 1;
    G[Q1][Q2] = G[Q1][Q2] + 10;
    Q1 = FNR();
    Q2 = FNR();

line_1200:
    K7 = K9;
    if (B9 != 1) {
        strcpy(X_str, "S");
        strcpy(X0_str, " ARE ");
    }

    /* Lines 1230-1280: Print orders */
    bc_print_str_ln("YOUR ORDERS ARE AS FOLLOWS:");
    bc_print_str("     DESTROY THE");
    bc_print_num_semi(K9);
    bc_print_str_ln("KLINGON WARSHIPS WHICH HAVE INVADED");
    bc_print_str_ln("   THE GALAXY BEFORE THEY CAN ATTACK FEDERATION HEADQUARTERS");
    bc_print_str("   ON STARDATE");
    bc_print_num_semi(T0 + T9);
    bc_print_str("  THIS GIVES YOU");
    bc_print_num_semi(T9);
    bc_print_str("DAYS.  THERE");
    bc_print_str_ln(X0_str);
    bc_print_str("  ");
    bc_print_num_semi(B9);
    bc_print_str("STARBASE");
    bc_print_str(X_str);
    bc_print_str_ln(" IN THE GALAXY FOR RESUPPLYING YOUR SHIP");
    bc_print_ln();

    /* Line 1300: Use RND for timing */
    (void)bc_rnd();

line_1320:
    /* Lines 1320-1390: Enter new quadrant */
    Z4 = Q1;
    Z5 = Q2;
    K3 = 0;
    B3 = 0;
    S3 = 0;
    G5 = 0;
    D4 = 0.5 * bc_rnd();
    Z[Q1][Q2] = G[Q1][Q2];
    if (Q1 < 1 || Q1 > 8 || Q2 < 1 || Q2 > 8) goto line_1600;

    gosub_9030();
    bc_print_ln();
    if (T0 != T) goto line_1490;
    bc_print_str_ln("YOUR MISSION BEGINS WITH YOUR STARSHIP LOCATED");
    bc_print_str("IN THE GALACTIC QUADRANT, '");
    bc_print_str(G2_str);
    bc_print_str_ln("'.");
    goto line_1500;

line_1490:
    bc_print_str("NOW ENTERING ");
    bc_print_str(G2_str);
    bc_print_str_ln(" QUADRANT . . .");

line_1500:
    bc_print_ln();
    K3 = bc_int(G[Q1][Q2] * 0.01);
    B3 = bc_int(G[Q1][Q2] * 0.1) - 10 * K3;
    S3 = G[Q1][Q2] - 100 * K3 - 10 * B3;
    if (K3 == 0) goto line_1590;
    bc_print_str_ln("COMBAT AREA      CONDITION RED");
    if (S > 200) goto line_1590;
    bc_print_str_ln("   SHIELDS DANGEROUSLY LOW");

line_1590:
    for (I = 1; I <= 3; I++) {
        K[I][1] = 0;
        K[I][2] = 0;
    }

line_1600:
    for (I = 1; I <= 3; I++) {
        K[I][3] = 0;
    }

    /* Initialize quadrant string */
    for (I = 0; I < 192; I++) {
        Q_str[I] = ' ';
    }
    Q_str[192] = '\0';

    /* Line 1680: Position Enterprise */
    strcpy(A_str, "<*>");
    Z1 = S1;
    Z2 = S2;
    gosub_8670();

    if (K3 < 1) goto line_1820;

    /* Lines 1720-1780: Place Klingons */
    for (I = 1; I <= K3; I++) {
        gosub_8590();
        strcpy(A_str, "+K+");
        Z1 = R1;
        Z2 = R2;
        gosub_8670();
        K[I][1] = R1;
        K[I][2] = R2;
        K[I][3] = S9 * (0.5 + bc_rnd());
    }

line_1820:
    if (B3 < 1) goto line_1910;

    /* Line 1880: Place starbase */
    gosub_8590();
    strcpy(A_str, ">!<");
    Z1 = R1;
    B4 = R1;
    Z2 = R2;
    B5 = R2;
    gosub_8670();

line_1910:
    /* Place stars */
    for (I = 1; I <= S3; I++) {
        gosub_8590();
        strcpy(A_str, " * ");
        Z1 = R1;
        Z2 = R2;
        gosub_8670();
    }

line_1980:
    gosub_6430();

    /* Lines 1990-2050: Check energy */
    if (S + E > 10) {
        if (E > 10 || D[7] == 0) goto line_2060;
    }
    bc_print_ln();
    bc_print_str_ln("** FATAL ERROR **   YOU'VE JUST STRANDED YOUR SHIP IN ");
    bc_print_str_ln("SPACE");
    bc_print_str("YOU HAVE INSUFFICIENT MANEUVERING ENERGY,");
    bc_print_str_ln(" AND SHIELD CONTROL");
    bc_print_str("IS PRESENTLY INCAPABLE OF CROSS");
    bc_print_str_ln("-CIRCUITING TO ENGINE ROOM!!");
    goto line_6220;

line_2060:
    /* Input command */
    bc_print_str("COMMAND");
    strcpy(input_str, bc_input_str_default());

    /* Lines 2080-2160: Parse command */
    for (I = 1; I <= 9; I++) {
        char cmd[4];
        strncpy(cmd, input_str, 3);
        cmd[3] = '\0';
        char a1_cmd[4];
        strncpy(a1_cmd, &A1_str[3*I - 3], 3);
        a1_cmd[3] = '\0';
        if (strcmp(cmd, a1_cmd) != 0) continue;

        switch (I) {
            case 1: goto line_2300;  /* NAV */
            case 2: goto line_1980;  /* SRS */
            case 3: goto line_4000;  /* LRS */
            case 4: goto line_4260;  /* PHA */
            case 5: goto line_4700;  /* TOR */
            case 6: goto line_5530;  /* SHE */
            case 7: goto line_5690;  /* DAM */
            case 8: goto line_7290;  /* COM */
            case 9: goto line_6270;  /* XXX */
        }
    }

    /* Lines 2160-2260: Print help */
    bc_print_str_ln("ENTER ONE OF THE FOLLOWING:");
    bc_print_str_ln("  NAV  (TO SET COURSE)");
    bc_print_str_ln("  SRS  (FOR SHORT RANGE SENSOR SCAN)");
    bc_print_str_ln("  LRS  (FOR LONG RANGE SENSOR SCAN)");
    bc_print_str_ln("  PHA  (TO FIRE PHASERS)");
    bc_print_str_ln("  TOR  (TO FIRE PHOTON TORPEDOES)");
    bc_print_str_ln("  SHE  (TO RAISE OR LOWER SHIELDS)");
    bc_print_str_ln("  DAM  (FOR DAMAGE CONTROL REPORTS)");
    bc_print_str_ln("  COM  (TO CALL ON LIBRARY-COMPUTER)");
    bc_print_str_ln("  XXX  (TO RESIGN YOUR COMMAND)");
    bc_print_ln();
    goto line_1990;

line_1990:
    goto line_2060;

    /* ================================================================
     * NAVIGATION (NAV) - Lines 2290-3870
     * ================================================================ */
line_2300:
    bc_print_str("COURSE (0-9)");
    C1 = bc_input_num_default();
    if (C1 == 9) C1 = 1;
    if (C1 >= 1 && C1 < 9) goto line_2350;
    bc_print_str_ln("   LT. SULU REPORTS, 'INCORRECT COURSE DATA, SIR!'");
    goto line_1990;

line_2350:
    strcpy(X_str, "8");
    if (D[1] < 0) strcpy(X_str, "0.2");
    bc_print_str("WARP FACTOR (0-");
    bc_print_str(X_str);
    bc_print_str(")");
    W1 = bc_input_num_default();
    if (D[1] < 0 && W1 > 0.2) goto line_2470;
    if (W1 > 0 && W1 <= 8) goto line_2490;
    if (W1 == 0) goto line_1990;
    bc_print_str("   CHIEF ENGINEER SCOTT REPORTS 'THE ENGINES WON'T TAKE");
    bc_print_str(" WARP ");
    bc_print_num_semi(W1);
    bc_print_str_ln("!'");
    goto line_1990;

line_2470:
    bc_print_str_ln("WARP ENGINES ARE DAMAGED.  MAXIUM SPEED = WARP 0.2");
    goto line_1990;

line_2490:
    N_moves = bc_int(W1 * 8 + 0.5);
    N_moves_g = N_moves;
    if (E - N_moves >= 0) goto line_2590;
    bc_print_str_ln("ENGINEERING REPORTS   'INSUFFICIENT ENERGY AVAILABLE");
    bc_print_str("                       FOR MANEUVERING AT WARP");
    bc_print_num_semi(W1);
    bc_print_str_ln("!'");
    if (S < N_moves - E || D[7] < 0) goto line_1990;
    bc_print_str("DEFLECTOR CONTROL ROOM ACKNOWLEDGES");
    bc_print_num_semi(S);
    bc_print_str_ln("UNITS OF ENERGY");
    bc_print_str_ln("                         PRESENTLY DEPLOYED TO SHIELDS.");
    goto line_1990;

line_2590:
    /* Lines 2590-2700: Klingons move */
    for (I = 1; I <= K3; I++) {
        if (K[I][3] == 0) continue;
        strcpy(A_str, "   ");
        Z1 = K[I][1];
        Z2 = K[I][2];
        gosub_8670();
        gosub_8590();
        K[I][1] = Z1 = R1;
        K[I][2] = Z2 = R2;
        strcpy(A_str, "+K+");
        gosub_8670();
    }

    gosub_6000();
    D1 = 0;
    D6 = W1;
    if (W1 >= 1) D6 = 1;

    /* Lines 2770-2880: Repair damage */
    for (I = 1; I <= 8; I++) {
        if (D[I] >= 0) continue;
        D[I] = D[I] + D6;
        if (D[I] > -0.1 && D[I] < 0) {
            D[I] = -0.1;
            continue;
        }
        if (D[I] < 0) continue;
        if (D1 != 1) {
            D1 = 1;
            bc_print_str("DAMAGE CONTROL REPORT:  ");
        }
        bc_tab(8);
        R1 = I;
        gosub_8790();
        bc_print_str(G2_str);
        bc_print_str_ln(" REPAIR COMPLETED.");
    }

    /* Lines 2880-3060: Random damage/repair */
    if (bc_rnd() > 0.2) goto line_3070;
    R1 = FNR();
    if (bc_rnd() >= 0.6) goto line_3000;
    D[(int)R1] = D[(int)R1] - (bc_rnd() * 5 + 1);
    bc_print_str("DAMAGE CONTROL REPORT:  ");
    gosub_8790();
    bc_print_str(G2_str);
    bc_print_str_ln(" DAMAGED");
    bc_print_ln();
    goto line_3070;

line_3000:
    D[(int)R1] = D[(int)R1] + bc_rnd() * 3 + 1;
    bc_print_str("DAMAGE CONTROL REPORT:  ");
    gosub_8790();
    bc_print_str(G2_str);
    bc_print_str_ln(" STATE OF REPAIR IMPROVED");
    bc_print_ln();

line_3070:
    /* Lines 3070-3360: Move starship */
    strcpy(A_str, "   ");
    Z1 = bc_int(S1);
    Z2 = bc_int(S2);
    gosub_8670();

    X1 = C[(int)C1][1] + (C[(int)C1 + 1][1] - C[(int)C1][1]) * (C1 - bc_int(C1));
    X = S1;
    Y = S2;
    X2 = C[(int)C1][2] + (C[(int)C1 + 1][2] - C[(int)C1][2]) * (C1 - bc_int(C1));
    Q4 = Q1;
    Q5 = Q2;

    for (I = 1; I <= (int)N_moves; I++) {
        S1 = S1 + X1;
        S2 = S2 + X2;
        if (S1 < 1 || S1 >= 9 || S2 < 1 || S2 >= 9) goto line_3500;
        S8 = bc_int(S1) * 24 + bc_int(S2) * 3 - 26;
        if (Q_str[S8] == ' ' && Q_str[S8+1] == ' ') continue;
        S1 = bc_int(S1 - X1);
        S2 = bc_int(S2 - X2);
        bc_print_str("WARP ENGINES SHUT DOWN AT ");
        bc_print_str("SECTOR");
        bc_print_num_semi(S1);
        bc_print_str(",");
        bc_print_num_semi(S2);
        bc_print_str_ln("DUE TO BAD NAVAGATION");
        goto line_3370;
    }
    S1 = bc_int(S1);
    S2 = bc_int(S2);

line_3370:
    strcpy(A_str, "<*>");
    Z1 = bc_int(S1);
    Z2 = bc_int(S2);
    gosub_8670();
    gosub_3910();
    T8_time = 1;
    if (W1 < 1) T8_time = 0.1 * bc_int(10 * W1);
    T = T + T8_time;
    if (T > T0 + T9) goto line_6220;
    goto line_1980;

line_3500:
    /* Lines 3500-3870: Exceeded quadrant limits */
    X = 8 * Q1 + X + N_moves * X1;
    Y = 8 * Q2 + Y + N_moves * X2;
    Q1 = bc_int(X / 8);
    Q2 = bc_int(Y / 8);
    S1 = bc_int(X - Q1 * 8);
    S2 = bc_int(Y - Q2 * 8);
    if (S1 == 0) { Q1 = Q1 - 1; S1 = 8; }
    if (S2 == 0) { Q2 = Q2 - 1; S2 = 8; }
    X5 = 0;
    if (Q1 < 1) { X5 = 1; Q1 = 1; S1 = 1; }
    if (Q1 > 8) { X5 = 1; Q1 = 8; S1 = 8; }
    if (Q2 < 1) { X5 = 1; Q2 = 1; S2 = 1; }
    if (Q2 > 8) { X5 = 1; Q2 = 8; S2 = 8; }
    if (X5 == 0) goto line_3860;
    bc_print_str_ln("LT. UHURA REPORTS MESSAGE FROM STARFLEET COMMAND:");
    bc_print_str_ln("  'PERMISSION TO ATTEMPT CROSSING OF GALACTIC PERIMETER");
    bc_print_str_ln("  IS HEREBY *DENIED*.  SHUT DOWN YOUR ENGINES.'");
    bc_print_str_ln("CHIEF ENGINEER SCOTT REPORTS  'WARP ENGINES SHUT DOWN");
    bc_print_str("  AT SECTOR");
    bc_print_num_semi(S1);
    bc_print_str(",");
    bc_print_num_semi(S2);
    bc_print_str("OF QUADRANT");
    bc_print_num_semi(Q1);
    bc_print_str(",");
    bc_print_num_semi(Q2);
    bc_print_str_ln(".'");
    if (T > T0 + T9) goto line_6220;

line_3860:
    if (8 * Q1 + Q2 == 8 * Q4 + Q5) goto line_3370;
    T = T + 1;
    gosub_3910();
    goto line_1320;

    /* ================================================================
     * LONG RANGE SENSORS (LRS) - Lines 3990-4230
     * ================================================================ */
line_4000:
    if (D[3] < 0) {
        bc_print_str_ln("LONG RANGE SENSORS ARE INOPERABLE");
        goto line_1990;
    }
    bc_print_str("LONG RANGE SCAN FOR QUADRANT");
    bc_print_num_semi(Q1);
    bc_print_str(",");
    bc_print_num_ln(Q2);
    strcpy(O1_str, "-------------------");
    bc_print_str_ln(O1_str);
    for (I = Q1 - 1; I <= Q1 + 1; I++) {
        N_arr[1] = -1; N_arr[2] = -2; N_arr[3] = -3;
        for (J = Q2 - 1; J <= Q2 + 1; J++) {
            if (I > 0 && I < 9 && J > 0 && J < 9) {
                N_arr[J - Q2 + 2] = G[I][J];
                Z[I][J] = G[I][J];
            }
        }
        for (L = 1; L <= 3; L++) {
            bc_print_str(": ");
            if (N_arr[L] < 0) {
                bc_print_str("*** ");
            } else {
                char num_str[10];
                int val = (int)N_arr[L] + 1000;
                sprintf(num_str, "%d", val);
                bc_print_str(num_str + 1);  /* Skip leading 1 */
                bc_print_str(" ");
            }
        }
        bc_print_str_ln(":");
        bc_print_str_ln(O1_str);
    }
    goto line_1990;

    /* ================================================================
     * PHASERS (PHA) - Lines 4250-4690
     * ================================================================ */
line_4260:
    if (D[4] < 0) {
        bc_print_str_ln("PHASERS INOPERATIVE");
        goto line_1990;
    }
    if (K3 > 0) goto line_4330;
    bc_print_str_ln("SCIENCE OFFICER SPOCK REPORTS  'SENSORS SHOW NO ENEMY SHIPS");
    bc_print_str_ln("                                IN THIS QUADRANT'");
    goto line_1990;

line_4330:
    if (D[8] < 0) bc_print_str_ln("COMPUTER FAILURE HAMPERS ACCURACY");
    bc_print_str("PHASERS LOCKED ON TARGET;  ");
    bc_print_str("ENERGY AVAILABLE =");
    bc_print_num_semi(E);
    bc_print_str_ln("UNITS");
    bc_print_str("NUMBER OF UNITS TO FIRE");
    X = bc_input_num_default();
    if (X <= 0) goto line_1990;
    if (E - X < 0) goto line_4330;
    E = E - X;
    if (D[7] < 0) X = X * bc_rnd();
    H1 = bc_int(X / K3);
    for (I = 1; I <= 3; I++) {
        if (K[I][3] <= 0) continue;
        H = bc_int((H1 / FND(0)) * (bc_rnd() + 2));
        if (H <= 0.15 * K[I][3]) {
            bc_print_str("SENSORS SHOW NO DAMAGE TO ENEMY AT ");
            bc_print_num_semi(K[I][1]);
            bc_print_str(",");
            bc_print_num_ln(K[I][2]);
            continue;
        }
        K[I][3] = K[I][3] - H;
        bc_print_num_semi(H);
        bc_print_str("UNIT HIT ON KLINGON AT SECTOR");
        bc_print_num_semi(K[I][1]);
        bc_print_str(",");
        bc_print_num_ln(K[I][2]);
        if (K[I][3] <= 0) {
            bc_print_str_ln("*** KLINGON DESTROYED ***");
            K3 = K3 - 1;
            K9 = K9 - 1;
            Z1 = K[I][1];
            Z2 = K[I][2];
            strcpy(A_str, "   ");
            gosub_8670();
            K[I][3] = 0;
            G[Q1][Q2] = G[Q1][Q2] - 100;
            Z[Q1][Q2] = G[Q1][Q2];
            if (K9 <= 0) goto line_6370;
        } else {
            bc_print_str("   (SENSORS SHOW");
            bc_print_num_semi(K[I][3]);
            bc_print_str_ln("UNITS REMAINING)");
        }
    }
    gosub_6000();
    goto line_1990;

    /* ================================================================
     * TORPEDOES (TOR) - Lines 4690-5520
     * ================================================================ */
line_4700:
    if (P_torp <= 0) {
        bc_print_str_ln("ALL PHOTON TORPEDOES EXPENDED");
        goto line_1990;
    }
    if (D[5] < 0) {
        bc_print_str_ln("PHOTON TUBES ARE NOT OPERATIONAL");
        goto line_1990;
    }

line_4760:
    bc_print_str("PHOTON TORPEDO COURSE (1-9)");
    C1 = bc_input_num_default();
    if (C1 == 9) C1 = 1;
    if (C1 >= 1 && C1 < 9) goto line_4850;
    bc_print_str_ln("ENSIGN CHEKOV REPORTS,  'INCORRECT COURSE DATA, SIR!'");
    goto line_1990;

line_4850:
    X1 = C[(int)C1][1] + (C[(int)C1 + 1][1] - C[(int)C1][1]) * (C1 - bc_int(C1));
    E = E - 2;
    P_torp = P_torp - 1;
    X2 = C[(int)C1][2] + (C[(int)C1 + 1][2] - C[(int)C1][2]) * (C1 - bc_int(C1));
    X = S1;
    Y = S2;
    bc_print_str_ln("TORPEDO TRACK:");

line_4920:
    X = X + X1;
    Y = Y + X2;
    X3 = bc_int(X + 0.5);
    Y3 = bc_int(Y + 0.5);
    if (X3 < 1 || X3 > 8 || Y3 < 1 || Y3 > 8) goto line_5490;
    bc_print_str("               ");
    bc_print_num_semi(X3);
    bc_print_str(",");
    bc_print_num_ln(Y3);
    strcpy(A_str, "   ");
    Z1 = X;
    Z2 = Y;
    gosub_8830();
    if (Z3 != 0) goto line_4920;
    strcpy(A_str, "+K+");
    Z1 = X;
    Z2 = Y;
    gosub_8830();
    if (Z3 == 0) goto line_5210;
    bc_print_str_ln("*** KLINGON DESTROYED ***");
    K3 = K3 - 1;
    K9 = K9 - 1;
    if (K9 <= 0) goto line_6370;
    for (I = 1; I <= 3; I++) {
        if (X3 == K[I][1] && Y3 == K[I][2]) goto line_5190;
    }
    I = 3;
line_5190:
    K[I][3] = 0;
    goto line_5430;

line_5210:
    strcpy(A_str, " * ");
    Z1 = X;
    Z2 = Y;
    gosub_8830();
    if (Z3 == 0) goto line_5280;
    bc_print_str("STAR AT");
    bc_print_num_semi(X3);
    bc_print_str(",");
    bc_print_num_semi(Y3);
    bc_print_str_ln("ABSORBED TORPEDO ENERGY.");
    gosub_6000();
    goto line_1990;

line_5280:
    strcpy(A_str, ">!<");
    Z1 = X;
    Z2 = Y;
    gosub_8830();
    if (Z3 == 0) goto line_4760;
    bc_print_str_ln("*** STARBASE DESTROYED ***");
    B3 = B3 - 1;
    B9 = B9 - 1;
    if (B9 > 0 || K9 > T - T0 - T9) goto line_5400;
    bc_print_str_ln("THAT DOES IT, CAPTAIN!!  YOU ARE HEREBY RELIEVED OF COMMAND");
    bc_print_str_ln("AND SENTENCED TO 99 STARDATES AT HARD LABOR ON CYGNUS 12!!");
    goto line_6270;

line_5400:
    bc_print_str_ln("STARFLEET COMMAND REVIEWING YOUR RECORD TO CONSIDER");
    bc_print_str_ln("COURT MARTIAL!");
    D0 = 0;

line_5430:
    Z1 = X;
    Z2 = Y;
    strcpy(A_str, "   ");
    gosub_8670();
    G[Q1][Q2] = K3 * 100 + B3 * 10 + S3;
    Z[Q1][Q2] = G[Q1][Q2];
    gosub_6000();
    goto line_1990;

line_5490:
    bc_print_str_ln("TORPEDO MISSED");
    gosub_6000();
    goto line_1990;

    /* ================================================================
     * SHIELDS (SHE) - Lines 5520-5680
     * ================================================================ */
line_5530:
    if (D[7] < 0) {
        bc_print_str_ln("SHIELD CONTROL INOPERABLE");
        goto line_1990;
    }
    bc_print_str("ENERGY AVAILABLE =");
    bc_print_num_semi(E + S);
    bc_print_str("NUMBER OF UNITS TO SHIELDS");
    X = bc_input_num_default();
    if (X < 0 || S == X) {
        bc_print_str_ln("<SHIELDS UNCHANGED>");
        goto line_1990;
    }
    if (X <= E + S) goto line_5630;
    bc_print_str_ln("SHIELD CONTROL REPORTS  'THIS IS NOT THE FEDERATION TREASURY.'");
    bc_print_str_ln("<SHIELDS UNCHANGED>");
    goto line_1990;

line_5630:
    E = E + S - X;
    S = X;
    bc_print_str_ln("DEFLECTOR CONTROL ROOM REPORT:");
    bc_print_str("  'SHIELDS NOW AT");
    bc_print_num_semi(bc_int(S));
    bc_print_str_ln("UNITS PER YOUR COMMAND.'");
    goto line_1990;

    /* ================================================================
     * DAMAGE CONTROL (DAM) - Lines 5680-5980
     * ================================================================ */
line_5690:
    if (D[6] >= 0) goto line_5910;
    bc_print_str_ln("DAMAGE CONTROL REPORT NOT AVAILABLE");
line_5700:
    if (D0 == 0) goto line_1990;
    {
        double D3 = 0;
        for (I = 1; I <= 8; I++) {
            if (D[I] < 0) D3 = D3 + 0.1;
        }
        if (D3 == 0) goto line_1990;
        bc_print_ln();
        D3 = D3 + D4;
        if (D3 >= 1) D3 = 0.9;
        bc_print_str_ln("TECHNICIANS STANDING BY TO EFFECT REPAIRS TO YOUR SHIP;");
        bc_print_str("ESTIMATED TIME TO REPAIR:");
        bc_print_num_semi(0.01 * bc_int(100 * D3));
        bc_print_str_ln("STARDATES");
        bc_print_str("WILL YOU AUTHORIZE THE REPAIR ORDER (Y/N)");
        strcpy(input_str, bc_input_str_default());
        if (strcmp(input_str, "Y") != 0) goto line_1990;
        for (I = 1; I <= 8; I++) {
            if (D[I] < 0) D[I] = 0;
        }
        T = T + D3 + 0.1;
    }
    goto line_5910;

line_5910:
    bc_print_ln();
    bc_print_str_ln("DEVICE             STATE OF REPAIR");
    for (R1 = 1; R1 <= 8; R1++) {
        gosub_8790();
        bc_print_str(G2_str);
        /* Pad to column 25 */
        int pad = 25 - strlen(G2_str);
        for (int p = 0; p < pad; p++) bc_print_str(" ");
        bc_print_num_ln(bc_int(D[(int)R1] * 100) * 0.01);
    }
    bc_print_ln();
    if (D0 != 0) goto line_5700;
    goto line_1990;

    /* ================================================================
     * KLINGONS SHOOTING - Line 6000
     * (Implemented as subroutine gosub_6000)
     * ================================================================ */

    /* ================================================================
     * END OF GAME - Lines 6210-6410
     * ================================================================ */
line_6220:
    bc_print_str("IT IS STARDATE");
    bc_print_num_ln(T);
    goto line_6270;

line_6240:
    bc_print_ln();
    bc_print_str("THE ENTERPRISE HAS BEEN DESTROYED.  THEN FEDERATION ");
    bc_print_str_ln("WILL BE CONQUERED");
    goto line_6220;

line_6270:
    bc_print_str("THERE WERE");
    bc_print_num_semi(K9);
    bc_print_str_ln("KLINGON BATTLE CRUISERS LEFT AT");
    bc_print_str_ln("THE END OF YOUR MISSION.");
    bc_print_ln();
    bc_print_ln();
    if (B9 == 0) goto line_6360;
    bc_print_str_ln("THE FEDERATION IS IN NEED OF A NEW STARSHIP COMMANDER");
    bc_print_str_ln("FOR A SIMILAR MISSION -- IF THERE IS A VOLUNTEER,");
    bc_print_str("LET HIM STEP FORWARD AND ENTER 'AYE'");
    strcpy(input_str, bc_input_str_default());
    if (strcmp(input_str, "AYE") == 0) goto line_10;

line_6360:
    basic_compat_cleanup();
    return;

line_6370:
    bc_print_str_ln("CONGRULATION, CAPTAIN!  THEN LAST KLINGON BATTLE CRUISER");
    bc_print_str_ln("MENACING THE FDERATION HAS BEEN DESTROYED.");
    bc_print_ln();
    bc_print_str("YOUR EFFICIENCY RATING IS");
    bc_print_num_ln(1000 * pow((double)K7 / (T - T0), 2));
    goto line_6290;

line_6290:
    bc_print_ln();
    bc_print_ln();
    if (B9 == 0) goto line_6360;
    bc_print_str_ln("THE FEDERATION IS IN NEED OF A NEW STARSHIP COMMANDER");
    bc_print_str_ln("FOR A SIMILAR MISSION -- IF THERE IS A VOLUNTEER,");
    bc_print_str("LET HIM STEP FORWARD AND ENTER 'AYE'");
    strcpy(input_str, bc_input_str_default());
    if (strcmp(input_str, "AYE") == 0) goto line_10;
    goto line_6360;

    /* ================================================================
     * LIBRARY COMPUTER (COM) - Lines 7280-8520
     * ================================================================ */
line_7290:
    if (D[8] < 0) {
        bc_print_str_ln("COMPUTER DISABLED");
        goto line_1990;
    }
    bc_print_str("COMPUTER ACTIVE AND AWAITING COMMAND");
    {
        double A_cmd = bc_input_num_default();
        if (A_cmd < 0) goto line_1990;
        bc_print_ln();
        int H8 = 1;
        if (A_cmd == 0) goto line_7540;
        if (A_cmd == 1) goto line_7900;
        if (A_cmd == 2) goto line_8070;
        if (A_cmd == 3) goto line_8500;
        if (A_cmd == 4) goto line_8150;
        if (A_cmd == 5) goto line_7400;

        /* Lines 7360-7380: Print help */
        bc_print_str_ln("FUNCTIONS AVAILABLE FROM LIBRARY-COMPUTER:");
        bc_print_str_ln("   0 = CUMULATIVE GALACTIC RECORD");
        bc_print_str_ln("   1 = STATUS REPORT");
        bc_print_str_ln("   2 = PHOTON TORPEDO DATA");
        bc_print_str_ln("   3 = STARBASE NAV DATA");
        bc_print_str_ln("   4 = DIRECTION/DISTANCE CALCULATOR");
        bc_print_str_ln("   5 = GALAXY 'REGION NAME' MAP");
        bc_print_ln();
        goto line_7290;

line_7400:
        /* Galaxy region name map */
        H8 = 0;
        G5 = 1;
        bc_print_str_ln("                        THE GALAXY");
        goto line_7550;

line_7540:
        /* Cumulative galactic record */
        bc_print_ln();
        bc_print_str("        ");
        bc_print_str("COMPUTER RECORD OF GALAXY FOR QUADRANT");
        bc_print_num_semi(Q1);
        bc_print_str(",");
        bc_print_num_ln(Q2);
        bc_print_ln();

line_7550:
        bc_print_str_ln("       1     2     3     4     5     6     7     8");
        strcpy(O1_str, "     ----- ----- ----- ----- ----- ----- ----- -----");
        bc_print_str_ln(O1_str);
        for (I = 1; I <= 8; I++) {
            bc_print_num_semi(I);
            if (H8 == 0) goto line_7740;
            for (J = 1; J <= 8; J++) {
                bc_print_str("   ");
                if (Z[I][J] == 0) {
                    bc_print_str("***");
                } else {
                    char num_str[10];
                    int val = (int)Z[I][J] + 1000;
                    sprintf(num_str, "%d", val);
                    bc_print_str(num_str + 1);
                }
            }
            goto line_7850;

line_7740:
            Z4 = I;
            Z5 = 1;
            gosub_9030();
            {
                int J0 = 15 - strlen(G2_str) / 2;
                bc_tab(J0);
                bc_print_str(G2_str);
            }
            Z5 = 5;
            gosub_9030();
            {
                int J0 = 39 - strlen(G2_str) / 2;
                bc_tab(J0);
                bc_print_str(G2_str);
            }

line_7850:
            bc_print_ln();
            bc_print_str_ln(O1_str);
        }
        bc_print_ln();
        goto line_1990;

line_7900:
        /* Status report */
        bc_print_str_ln("   STATUS REPORT:");
        strcpy(X_str, "");
        if (K9 > 1) strcpy(X_str, "S");
        bc_print_str("KLINGON");
        bc_print_str(X_str);
        bc_print_str(" LEFT: ");
        bc_print_num_ln(K9);
        bc_print_str("MISSION MUST BE COMPLETED IN");
        bc_print_num_semi(0.1 * bc_int((T0 + T9 - T) * 10));
        bc_print_str_ln("STARDATES");
        strcpy(X_str, "S");
        if (B9 < 2) strcpy(X_str, "");
        if (B9 < 1) goto line_8010;
        bc_print_str("THE FEDERATION IS MAINTAINING");
        bc_print_num_semi(B9);
        bc_print_str("STARBASE");
        bc_print_str(X_str);
        bc_print_str_ln(" IN THE GALAXY");
        goto line_5690;

line_8010:
        bc_print_str_ln("YOUR STUPIDITY HAS LEFT YOU ON YOUR ON IN");
        bc_print_str_ln("  THE GALAXY -- YOU HAVE NO STARBASES LEFT!");
        goto line_5690;

line_8070:
        /* Photon torpedo data */
        if (K3 <= 0) {
            bc_print_str_ln("SCIENCE OFFICER SPOCK REPORTS  'SENSORS SHOW NO ENEMY SHIPS");
            bc_print_str_ln("                                IN THIS QUADRANT'");
            goto line_1990;
        }
        strcpy(X_str, "");
        if (K3 > 1) strcpy(X_str, "S");
        bc_print_str("FROM ENTERPRISE TO KLINGON BATTLE CRUSER");
        bc_print_str_ln(X_str);
        H8 = 0;
        for (I = 1; I <= 3; I++) {
            if (K[I][3] <= 0) continue;
            {
                double W1_t = K[I][1];
                double X_t = K[I][2];
                double C1_t = S1;
                double A_t = S2;
                /* Direction/distance calculation */
                X_t = X_t - A_t;
                A_t = C1_t - W1_t;
                double dir, dist;
                if (X_t < 0) {
                    if (A_t > 0) {
                        C1_t = 3;
                    } else if (X_t != 0) {
                        C1_t = 5;
                    } else {
                        C1_t = 7;
                    }
                    if (bc_abs(A_t) >= bc_abs(X_t)) {
                        dir = C1_t + bc_abs(X_t) / bc_abs(A_t);
                    } else {
                        dir = C1_t + ((bc_abs(X_t) - bc_abs(A_t)) + bc_abs(X_t)) / bc_abs(X_t);
                    }
                } else {
                    if (A_t < 0) {
                        C1_t = 7;
                    } else if (X_t > 0) {
                        C1_t = 1;
                    } else if (A_t == 0) {
                        C1_t = 5;
                    } else {
                        C1_t = 1;
                    }
                    if (bc_abs(A_t) <= bc_abs(X_t)) {
                        dir = C1_t + bc_abs(A_t) / bc_abs(X_t);
                    } else {
                        dir = C1_t + ((bc_abs(A_t) - bc_abs(X_t)) + bc_abs(A_t)) / bc_abs(A_t);
                    }
                }
                dist = bc_sqr(X_t * X_t + (C1_t - W1_t) * (C1_t - W1_t));
                /* Recalculate properly */
                X_t = K[I][2] - S2;
                A_t = S1 - K[I][1];
                dist = bc_sqr(X_t * X_t + A_t * A_t);
                bc_print_str("DIRECTION =");
                bc_print_num_ln(dir);
                bc_print_str("DISTANCE =");
                bc_print_num_ln(dist);
            }
        }
        goto line_1990;

line_8150:
        /* Direction/distance calculator */
        bc_print_str_ln("DIRECTION/DISTANCE CALCULATOR:");
        bc_print_str("YOU ARE AT QUADRANT ");
        bc_print_num_semi(Q1);
        bc_print_str(",");
        bc_print_num_semi(Q2);
        bc_print_str(" SECTOR ");
        bc_print_num_semi(S1);
        bc_print_str(",");
        bc_print_num_ln(S2);
        bc_print_str_ln("PLEASE ENTER");
        bc_print_str("  INITIAL COORDINATES (X,Y)");
        {
            double C1_t = bc_input_num_default();
            bc_print_str(",");
            double A_t = bc_input_num_default();
            bc_print_str("  FINAL COORDINATES (X,Y)");
            double W1_t = bc_input_num_default();
            bc_print_str(",");
            double X_t = bc_input_num_default();
            /* Calculate direction */
            X_t = X_t - A_t;
            A_t = C1_t - W1_t;
            double dir;
            if (X_t < 0) {
                if (A_t > 0) {
                    C1_t = 3;
                } else if (X_t != 0) {
                    C1_t = 5;
                } else {
                    C1_t = 7;
                }
                if (bc_abs(A_t) >= bc_abs(X_t)) {
                    dir = C1_t + bc_abs(X_t) / bc_abs(A_t);
                } else {
                    dir = C1_t + ((bc_abs(X_t) - bc_abs(A_t)) + bc_abs(X_t)) / bc_abs(X_t);
                }
            } else {
                if (A_t < 0) {
                    C1_t = 7;
                } else if (X_t > 0) {
                    C1_t = 1;
                } else if (A_t == 0) {
                    C1_t = 5;
                } else {
                    C1_t = 1;
                }
                if (bc_abs(A_t) <= bc_abs(X_t)) {
                    dir = C1_t + bc_abs(A_t) / bc_abs(X_t);
                } else {
                    dir = C1_t + ((bc_abs(A_t) - bc_abs(X_t)) + bc_abs(A_t)) / bc_abs(A_t);
                }
            }
            bc_print_str("DIRECTION =");
            bc_print_num_ln(dir);
            bc_print_str("DISTANCE =");
            bc_print_num_ln(bc_sqr(X_t * X_t + A_t * A_t));
        }
        goto line_1990;

line_8500:
        /* Starbase nav data */
        if (B3 != 0) {
            bc_print_str_ln("FROM ENTERPRISE TO STARBASE:");
            double W1_t = B4;
            double X_t = B5;
            double C1_t = S1;
            double A_t = S2;
            X_t = X_t - A_t;
            A_t = C1_t - W1_t;
            double dir;
            if (X_t < 0) {
                if (A_t > 0) {
                    C1_t = 3;
                } else if (X_t != 0) {
                    C1_t = 5;
                } else {
                    C1_t = 7;
                }
                if (bc_abs(A_t) >= bc_abs(X_t)) {
                    dir = C1_t + bc_abs(X_t) / bc_abs(A_t);
                } else {
                    dir = C1_t + ((bc_abs(X_t) - bc_abs(A_t)) + bc_abs(X_t)) / bc_abs(X_t);
                }
            } else {
                if (A_t < 0) {
                    C1_t = 7;
                } else if (X_t > 0) {
                    C1_t = 1;
                } else if (A_t == 0) {
                    C1_t = 5;
                } else {
                    C1_t = 1;
                }
                if (bc_abs(A_t) <= bc_abs(X_t)) {
                    dir = C1_t + bc_abs(A_t) / bc_abs(X_t);
                } else {
                    dir = C1_t + ((bc_abs(A_t) - bc_abs(X_t)) + bc_abs(A_t)) / bc_abs(A_t);
                }
            }
            bc_print_str("DIRECTION =");
            bc_print_num_ln(dir);
            bc_print_str("DISTANCE =");
            bc_print_num_ln(bc_sqr(X_t * X_t + A_t * A_t));
            goto line_1990;
        }
        bc_print_str("MR. SPOCK REPORTS,  'SENSORS SHOW NO STARBASES IN THIS");
        bc_print_str_ln(" QUADRANT.'");
        goto line_1990;
    }

    basic_compat_cleanup();
    return;

    /* Unreachable but keeps labels accessible */
    goto line_6240;
}

/* ================================================================
 * SUBROUTINES
 * ================================================================ */

/* Klingons shooting - Lines 5990-6200 */
static void gosub_6000(void) {
    int I;
    double H;
    if (K3 <= 0) return;
    if (D0 != 0) {
        bc_print_str_ln("STARBASE SHIELDS PROTECT THE ENTERPRISE");
        return;
    }
    for (I = 1; I <= 3; I++) {
        if (K[I][3] <= 0) continue;
        H = bc_int((K[I][3] / FND(1)) * (2 + bc_rnd()));
        S = S - H;
        K[I][3] = K[I][3] / (3 + bc_rnd_arg(0));
        bc_print_num_semi(H);
        bc_print_str("UNIT HIT ON ENTERPRISE FROM SECTOR");
        bc_print_num_semi(K[I][1]);
        bc_print_str(",");
        bc_print_num_ln(K[I][2]);
        if (S <= 0) {
            bc_print_ln();
            bc_print_str("THE ENTERPRISE HAS BEEN DESTROYED.  THEN FEDERATION ");
            bc_print_str_ln("WILL BE CONQUERED");
            bc_print_str("IT IS STARDATE");
            bc_print_num_ln(T);
            bc_print_str("THERE WERE");
            bc_print_num_semi(K9);
            bc_print_str_ln("KLINGON BATTLE CRUISERS LEFT AT");
            bc_print_str_ln("THE END OF YOUR MISSION.");
            basic_compat_cleanup();
            exit(0);
        }
        bc_print_str("      <SHIELDS DOWN TO");
        bc_print_num_semi(S);
        bc_print_str_ln("UNITS>");
        if (H < 20) continue;
        if (bc_rnd() > 0.6 || H / S <= 0.02) continue;
        R1 = FNR();
        D[(int)R1] = D[(int)R1] - H / S - 0.5 * bc_rnd();
        gosub_8790();
        bc_print_str("DAMAGE CONTROL REPORTS ");
        bc_print_str(G2_str);
        bc_print_str_ln(" DAMAGED BY THE HIT'");
    }
}

/* Short range scan and docking - Lines 6420-7260 */
static void gosub_6430(void) {
    int I, J;
    char C_str[10];
    char O1_str[64];
    /* Check for docking */
    for (I = (int)S1 - 1; I <= (int)S1 + 1; I++) {
        for (J = (int)S2 - 1; J <= (int)S2 + 1; J++) {
            if (bc_int(I + 0.5) < 1 || bc_int(I + 0.5) > 8 ||
                bc_int(J + 0.5) < 1 || bc_int(J + 0.5) > 8) continue;
            strcpy(A_str, ">!<");
            Z1 = I;
            Z2 = J;
            gosub_8830();
            if (Z3 == 1) goto line_6580;
        }
    }
    D0 = 0;
    goto line_6650;

line_6580:
    D0 = 1;
    strcpy(C_str, "DOCKED");
    E = E0;
    P_torp = P0;
    bc_print_str_ln("SHIELDS DROPPED FOR DOCKING PURPOSES");
    S = 0;
    goto line_6720;

line_6650:
    if (K3 > 0) {
        strcpy(C_str, "*RED*");
        goto line_6720;
    }
    strcpy(C_str, "GREEN");
    if (E < E0 * 0.1) strcpy(C_str, "YELLOW");

line_6720:
    if (D[2] >= 0) goto line_6770;
    bc_print_ln();
    bc_print_str_ln("*** SHORT RANGE SENSORS ARE OUT ***");
    bc_print_ln();
    return;

line_6770:
    strcpy(O1_str, "---------------------------------");
    bc_print_str_ln(O1_str);
    for (I = 1; I <= 8; I++) {
        for (J = (I - 1) * 24; J < (I - 1) * 24 + 22; J += 3) {
            bc_print_str(" ");
            char seg[4];
            strncpy(seg, &Q_str[J], 3);
            seg[3] = '\0';
            bc_print_str(seg);
        }
        switch (I) {
            case 1:
                bc_print_str("        STARDATE          ");
                bc_print_num_ln(bc_int(T * 10) * 0.1);
                break;
            case 2:
                bc_print_str("        CONDITION          ");
                bc_print_str_ln(C_str);
                break;
            case 3:
                bc_print_str("        QUADRANT          ");
                bc_print_num_semi(Q1);
                bc_print_str(",");
                bc_print_num_ln(Q2);
                break;
            case 4:
                bc_print_str("        SECTOR            ");
                bc_print_num_semi(S1);
                bc_print_str(",");
                bc_print_num_ln(S2);
                break;
            case 5:
                bc_print_str("        PHOTON TORPEDOES  ");
                bc_print_num_ln(bc_int(P_torp));
                break;
            case 6:
                bc_print_str("        TOTAL ENERGY      ");
                bc_print_num_ln(bc_int(E + S));
                break;
            case 7:
                bc_print_str("        SHIELDS           ");
                bc_print_num_ln(bc_int(S));
                break;
            case 8:
                bc_print_str("        KLINGONS REMAINING");
                bc_print_num_ln(bc_int(K9));
                break;
        }
    }
    bc_print_str_ln(O1_str);
}

/* Find empty place in quadrant - Lines 8580-8600 */
static void gosub_8590(void) {
    do {
        R1 = FNR();
        R2 = FNR();
        strcpy(A_str, "   ");
        Z1 = R1;
        Z2 = R2;
        gosub_8830();
    } while (Z3 == 0);
}

/* Insert in quadrant string - Lines 8660-8700 */
static void gosub_8670(void) {
    S8 = bc_int(Z2 - 0.5) * 3 + bc_int(Z1 - 0.5) * 24;
    if (strlen(A_str) != 3) {
        bc_print_str_ln("ERROR");
        return;
    }
    Q_str[S8] = A_str[0];
    Q_str[S8 + 1] = A_str[1];
    Q_str[S8 + 2] = A_str[2];
}

/* Print device name - Lines 8780-8806 */
static void gosub_8790(void) {
    switch ((int)R1) {
        case 1: strcpy(G2_str, "WARP ENGINES"); break;
        case 2: strcpy(G2_str, "SHORT RANGE SENSORS"); break;
        case 3: strcpy(G2_str, "LONG RANGE SENSORS"); break;
        case 4: strcpy(G2_str, "PHASER CONTROL"); break;
        case 5: strcpy(G2_str, "PHOTON TUBES"); break;
        case 6: strcpy(G2_str, "DAMAGE CONTROL"); break;
        case 7: strcpy(G2_str, "SHIELD CONTROL"); break;
        case 8: strcpy(G2_str, "LIBRARY-COMPUTER"); break;
    }
}

/* String comparison in quadrant - Lines 8820-8900 */
static void gosub_8830(void) {
    int z1i = bc_int(Z1 + 0.5);
    int z2i = bc_int(Z2 + 0.5);
    S8 = (z2i - 1) * 3 + (z1i - 1) * 24;
    Z3 = 0;
    if (Q_str[S8] != A_str[0] || Q_str[S8 + 1] != A_str[1] || Q_str[S8 + 2] != A_str[2]) return;
    Z3 = 1;
}

/* Quadrant name - Lines 9010-9260 */
static void gosub_9030(void) {
    const char *names1[] = {"", "ANTARES", "RIGEL", "PROCYON", "VEGA",
                           "CANOPUS", "ALTAIR", "SAGITTARIUS", "POLLUX"};
    const char *names2[] = {"", "SIRIUS", "DENEB", "CAPELLA", "BETELGEUSE",
                           "ALDEBARAN", "REGULUS", "ARCTURUS", "SPICA"};
    const char *suffixes[] = {"", " I", " II", " III", " IV"};

    if (Z5 <= 4) {
        strcpy(G2_str, names1[Z4]);
    } else {
        strcpy(G2_str, names2[Z4]);
    }

    if (G5 != 1) {
        int suffix_idx = ((Z5 - 1) % 4) + 1;
        strcat(G2_str, suffixes[suffix_idx]);
    }
}

/* Maneuver energy - Lines 3900-3980 */
static void gosub_3910(void) {
    E = E - N_moves_g - 10;
    if (E >= 0) return;
    bc_print_str_ln("SHIELD CONTROL SUPPLIES ENERGY TO COMPLETE THE MANEUVER.");
    S = S + E;
    E = 0;
    if (S <= 0) S = 0;
}
