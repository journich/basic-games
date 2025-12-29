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

static double D, Z, Z1;
static int T, P;
static int S[2];  /* S(0) = opponent, S(1) = Dartmouth */
static char O_str[256];

/* Forward declarations */
static void gosub_600(void);
static void gosub_4000(void);
static void gosub_6000(void);
static void gosub_6010(void);
static void gosub_7000(void);

/* Flag to control flow after gosub_4000 */
static int return_to;

static void run_game(void) {
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 5-8: Title */
    bc_tab(31); bc_print_str_ln("BASKETBALL");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 10-72: Instructions */
    bc_print_str_ln("THIS IS DARTMOUTH COLLEGE BASKETBALL.  YOU WILL BE DARTMOUTH");
    bc_print_str_ln(" CAPTAIN AND PLAYMAKER.  CALL SHOTS AS FOLLOWS:  1. LONG");
    bc_print_str_ln(" (30 FT.) JUMP SHOT; 2. SHORT (15 FT.) JUMP SHOT; 3. LAY");
    bc_print_str_ln(" UP; 4. SET SHOT.");
    bc_print_str_ln("BOTH TEAMS WILL USE THE SAME DEFENSE.  CALL DEFENSE AS");
    bc_print_str_ln("FOLLOWS:  6. PRESS; 6.5 MAN-TO MAN; 7. ZONE; 7.5 NONE.");
    bc_print_str_ln("TO CHANGE DEFENSE, JUST TYPE 0 AS YOUR NEXT SHOT.");

line_76:
    bc_print_str("YOUR STARTING DEFENSE WILL BE? ");
    D = bc_input_num_default();
    if (D < 6) goto line_2010;

    /* Line 79-80 */
    bc_print_ln();
    bc_print_str("CHOOSE YOUR OPPONENT? ");
    strcpy(O_str, bc_input_str_default());

    /* Initialize scores and time */
    S[0] = 0;
    S[1] = 0;
    T = 0;

line_370:
    bc_print_str_ln("CENTER JUMP");

    /* Line 390 */
    if (bc_rnd() > 3.0 / 5.0) goto line_420;

    /* Line 400-410 */
    bc_print_str(O_str);
    bc_print_str_ln(" CONTROLS THE TAP.");
    goto line_3000;

line_420:
    bc_print_str_ln("DARTMOUTH CONTROLS THE TAP.");

line_425:
    bc_print_ln();

line_430:
    bc_print_str("YOUR SHOT? ");
    Z = bc_input_num_default();

    /* Line 440 */
    P = 0;

    /* Lines 445-447 */
    if (Z != bc_int(Z)) goto line_455;
    if (Z < 0 || Z > 4) goto line_455;
    goto line_460;

line_455:
    bc_print_str("INCORRECT ANSWER.  RETYPE IT. ");
    goto line_430;

line_460:
    if (bc_rnd() < 0.5) goto line_1000;

    /* Line 480 */
    if (T < 100) goto line_1000;

line_490:
    /* Lines 490-520: End of game */
    bc_print_ln();
    if (S[1] != S[0]) goto line_510;

    /* Lines 492-500: Overtime */
    bc_print_ln();
    bc_print_str_ln("   ***** END OF SECOND HALF *****");
    bc_print_ln();
    bc_print_str_ln("SCORE AT END OF REGULATION TIME:");
    bc_print_str("        DARTMOUTH:");
    bc_print_num_semi(S[1]);
    bc_print_str("  ");
    bc_print_str(O_str);
    bc_print_str(":");
    bc_print_num_ln(S[0]);
    bc_print_ln();
    bc_print_str_ln("BEGIN TWO MINUTE OVERTIME PERIOD");
    T = 93;
    goto line_370;

line_510:
    bc_print_str_ln("   ***** END OF GAME *****");
    bc_print_str("FINAL SCORE: DARTMOUTH:");
    bc_print_num_semi(S[1]);
    bc_print_str("  ");
    bc_print_str(O_str);
    bc_print_str(":");
    bc_print_num_ln(S[0]);
    goto end_game;

line_1000:
    /* ON Z GOTO 1040, 1040 (for Z=1 or Z=2) */
    if (Z == 1 || Z == 2) goto line_1040;
    goto line_1300;

line_1040:
    T = T + 1;
    if (T == 50) goto line_8000;
    if (T == 92) gosub_600();

line_1050:
    bc_print_str_ln("JUMP SHOT");
    if (bc_rnd() > 0.341 * D / 8) goto line_1090;

    /* Line 1070-1085 */
    bc_print_str_ln("SHOT IS GOOD.");
    gosub_7000();
    goto line_3000;

line_1090:
    if (bc_rnd() > 0.682 * D / 8) goto line_1200;

    /* Line 1100 */
    bc_print_str_ln("SHOT IS OFF TARGET.");
    if (D / 6 * bc_rnd() > 0.45) goto line_1130;

    /* Line 1110 */
    bc_print_str_ln("DARTMOUTH CONTROLS THE REBOUND.");
    goto line_1145;

line_1130:
    bc_print_str("REBOUND TO ");
    bc_print_str_ln(O_str);
    goto line_3000;

line_1145:
    if (bc_rnd() > 0.4) goto line_1158;
    goto line_1300;

line_1158:
    if (D == 6) goto line_5100;

line_1160:
    bc_print_str("BALL PASSED BACK TO YOU. ");
    goto line_430;

line_1200:
    if (bc_rnd() > 0.782 * D / 8) goto line_1250;

    /* Line 1210 */
    bc_print_str("SHOT IS BLOCKED.  BALL CONTROLLED BY ");
    if (bc_rnd() > 0.5) goto line_1242;

    /* Line 1235-1240 */
    bc_print_str_ln("DARTMOUTH.");
    goto line_430;

line_1242:
    bc_print_str(O_str);
    bc_print_str_ln(".");
    goto line_3000;

line_1250:
    if (bc_rnd() > 0.843 * D / 8) goto line_1270;

    /* Line 1255-1265 */
    bc_print_str_ln("SHOOTER IS FOULED.  TWO SHOTS.");
    gosub_4000();
    goto line_3000;

line_1270:
    bc_print_str_ln("CHARGING FOUL.  DARTMOUTH LOSES BALL.");
    goto line_3000;

line_1300:
    T = T + 1;
    if (T == 50) goto line_8000;
    if (T == 92) gosub_600();

line_1305:
    if (Z == 0) goto line_2010;
    if (Z > 3) goto line_1700;

    /* Line 1320 */
    bc_print_str_ln("LAY UP.");

line_1330:
    if (7.0 / D * bc_rnd() > 0.4) goto line_1360;

    /* Line 1340-1355 */
    bc_print_str_ln("SHOT IS GOOD.  TWO POINTS.");
    gosub_7000();
    goto line_3000;

line_1360:
    if (7.0 / D * bc_rnd() > 0.7) goto line_1500;

    /* Line 1370 */
    bc_print_str_ln("SHOT IS OFF THE RIM.");
    if (bc_rnd() > 2.0 / 3.0) goto line_1415;

    /* Line 1390-1400 */
    bc_print_str(O_str);
    bc_print_str_ln(" CONTROLS THE REBOUND.");
    goto line_3000;

line_1415:
    bc_print_str_ln("DARTMOUTH CONTROLS THE REBOUND.");
    if (bc_rnd() > 0.4) goto line_1440;
    goto line_1300;

line_1440:
    bc_print_str("BALL PASSED BACK TO YOU.");
    goto line_430;

line_1500:
    if (7.0 / D * bc_rnd() > 0.875) goto line_1600;

    /* Line 1510-1530 */
    bc_print_str_ln("SHOOTER FOULED.  TWO SHOTS.");
    gosub_4000();
    goto line_3000;

line_1600:
    if (7.0 / D * bc_rnd() > 0.925) goto line_1630;

    /* Line 1610-1620 */
    bc_print_str("SHOT BLOCKED. ");
    bc_print_str(O_str);
    bc_print_str_ln("'S BALL.");
    goto line_3000;

line_1630:
    bc_print_str_ln("CHARGING FOUL.  DARTMOUTH LOSES THE BALL.");
    goto line_3000;

line_1700:
    bc_print_str_ln("SET SHOT.");
    goto line_1330;

line_2010:
    bc_print_str("YOUR NEW DEFENSIVE ALLIGNMENT IS? ");
    D = bc_input_num_default();
    if (D < 6) goto line_2010;
    goto line_425;

line_3000:
    P = 1;
    T = T + 1;
    if (T == 50) goto line_8000;

line_3018:
    bc_print_ln();
    Z1 = 10.0 / 4.0 * bc_rnd() + 1;
    if (Z1 > 2) goto line_3500;

    /* Line 3040 */
    bc_print_str_ln("JUMP SHOT.");
    if (8.0 / D * bc_rnd() > 0.35) goto line_3100;

    /* Line 3060-3090 */
    bc_print_str_ln("SHOT IS GOOD.");
    gosub_6000();
    goto line_425;

line_3100:
    if (8.0 / D * bc_rnd() > 0.75) goto line_3200;

    /* Line 3105 */
    bc_print_str_ln("SHOT IS OFF RIM.");

line_3110:
    if (D / 6 * bc_rnd() > 0.5) goto line_3150;

    /* Line 3120-3130 */
    bc_print_str_ln("DARTMOUTH CONTROLS THE REBOUND.");
    goto line_425;

line_3150:
    bc_print_str(O_str);
    bc_print_str_ln(" CONTROLS THE REBOUND.");
    if (D == 6) goto line_5000;

line_3165:
    if (bc_rnd() > 0.5) goto line_3175;

    /* Line 3168-3170 */
    bc_print_str("PASS BACK TO ");
    bc_print_str(O_str);
    bc_print_str_ln(" GUARD.");
    goto line_3000;

line_3175:
    goto line_3500;

line_3200:
    if (8.0 / D * bc_rnd() > 0.9) goto line_3310;

    /* Line 3210-3230 */
    bc_print_str_ln("PLAYER FOULED.  TWO SHOTS.");
    gosub_4000();
    goto line_425;

line_3310:
    bc_print_str_ln("OFFENSIVE FOUL.  DARTMOUTH'S BALL.");
    goto line_425;

line_3500:
    if (Z1 > 3) goto line_3800;

    /* Line 3510 */
    bc_print_str_ln("LAY UP.");

line_3520:
    if (7.0 / D * bc_rnd() > 0.413) goto line_3600;

    /* Line 3530-3550 */
    bc_print_str_ln("SHOT IS GOOD.");
    gosub_6000();
    goto line_425;

line_3600:
    bc_print_str_ln("SHOT IS MISSED.");
    goto line_3110;

line_3800:
    bc_print_str_ln("SET SHOT.");
    goto line_3520;

line_5000:
    if (bc_rnd() > 0.75) goto line_5010;
    goto line_3165;

line_5010:
    bc_print_str_ln("BALL STOLEN.  EASY LAY UP FOR DARTMOUTH.");
    gosub_7000();
    goto line_3000;

line_5100:
    if (bc_rnd() > 0.6) goto line_5120;
    goto line_1160;

line_5120:
    bc_print_str("PASS STOLEN BY ");
    bc_print_str(O_str);
    bc_print_str_ln(" EASY LAYUP.");
    gosub_6000();
    goto line_425;

line_8000:
    bc_print_ln();
    bc_print_str_ln("   ***** END OF FIRST HALF *****");
    bc_print_ln();
    bc_print_str("SCORE: DARTMOUTH:");
    bc_print_num_semi(S[1]);
    bc_print_str("  ");
    bc_print_str(O_str);
    bc_print_str(":");
    bc_print_num_ln(S[0]);
    bc_print_ln();
    bc_print_ln();
    goto line_370;

end_game:
    basic_compat_cleanup();
}

static void gosub_600(void) {
    /* Lines 600-630 */
    bc_print_ln();
    bc_print_str_ln("   *** TWO MINUTES LEFT IN THE GAME ***");
    bc_print_ln();
}

static void gosub_4000(void) {
    /* Lines 4000-4110: Foul shooting */
    if (bc_rnd() > 0.49) goto line_4050;

    /* Line 4020-4041 */
    bc_print_str_ln("SHOOTER MAKES BOTH SHOTS.");
    S[1 - P] = S[1 - P] + 2;
    gosub_6010();
    return;

line_4050:
    if (bc_rnd() > 0.75) goto line_4100;

    /* Line 4060-4080 */
    bc_print_str_ln("SHOOTER MAKES ONE SHOT AND MISSES ONE.");
    S[1 - P] = S[1 - P] + 1;
    gosub_6010();
    return;

line_4100:
    bc_print_str_ln("BOTH SHOTS MISSED.");
    gosub_6010();
}

static void gosub_6000(void) {
    /* Line 6000 */
    S[0] = S[0] + 2;
    gosub_6010();
}

static void gosub_6010(void) {
    /* Lines 6010-6020 */
    bc_print_str("SCORE: ");
    bc_print_num_semi(S[1]);
    bc_print_str("TO");
    bc_print_num_ln(S[0]);
}

static void gosub_7000(void) {
    /* Lines 7000-7020 */
    S[1] = S[1] + 2;
    gosub_6010();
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
