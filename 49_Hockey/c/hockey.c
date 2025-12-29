/*
 * Hockey - C Port
 * From "BASIC Computer Games" by David Ahl (1978)
 * Original by Robert Puopolo, 1973
 *
 * A two-player hockey simulation game where each team controls 6 players
 * (left wing, center, right wing, left defense, right defense, goalkeeper).
 * Players choose pass combinations and shot types to score goals.
 *
 * Game Flow:
 * 1. Enter team names and player rosters
 * 2. For each minute of play:
 *    - Random face-off determines puck control
 *    - Player chooses number of passes (0-3)
 *    - Game generates passing plays based on count
 *    - Player chooses shot type (slapshot, wristshot, backhand, snap shot)
 *    - Player aims at goal area (4 corners)
 *    - Random outcome determines save or goal
 * 3. Final score and statistics displayed
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basic_compat.h"

/*
 * Global Game State
 * Arrays use 1-based indexing to match BASIC conventions
 */

/* Team A player names: A$(1-6) = players, A$(7) = team name */
static char a_str[8][64];

/* Team B player names: B$(1-6) = players, B$(7) = team name */
static char b_str[8][64];

/* Multi-purpose array H():
 * H(1-5): Player indices during passing plays
 * H(8): Team B goals
 * H(9): Team A goals
 * H(20): Random roll for goal determination
 */
static int h[21];

/* Scoring statistics arrays (1-5 for 5 skaters, goalie doesn't score) */
static int t[6];   /* Team A goals per player */
static int t1[6];  /* Team A assists per player */
static int t2[6];  /* Team B goals per player */
static int t3[6];  /* Team B assists per player */

/* Shots on net counters */
static int s2 = 0;  /* Team A shots */
static int s3 = 0;  /* Team B shots */

/*
 * print_instructions - Display game instructions
 * Explains pass, shot type, and target area inputs
 */
static void print_instructions(void) {
    bc_print_ln();
    bc_print_str_ln("THIS IS A SIMULATED HOCKEY GAME.");
    bc_print_str_ln("QUESTION     RESPONSE");
    bc_print_str_ln("PASS         TYPE IN THE NUMBER OF PASSES YOU WOULD");
    bc_print_str_ln("             LIKE TO MAKE, FROM 0 TO 3.");
    bc_print_str_ln("SHOT         TYPE THE NUMBER CORRESPONDING TO THE SHOT");
    bc_print_str_ln("             YOU WANT TO MAKE.  ENTER:");
    bc_print_str_ln("             1 FOR A SLAPSHOT");
    bc_print_str_ln("             2 FOR A WRISTSHOT");
    bc_print_str_ln("             3 FOR A BACKHAND");
    bc_print_str_ln("             4 FOR A SNAP SHOT");
    bc_print_str_ln("AREA         TYPE IN THE NUMBER CORRESPONDING TO");
    bc_print_str_ln("             THE AREA YOU ARE AIMING AT.  ENTER:");
    bc_print_str_ln("             1 FOR UPPER LEFT HAND CORNER");
    bc_print_str_ln("             2 FOR UPPER RIGHT HAND CORNER");
    bc_print_str_ln("             3 FOR LOWER LEFT HAND CORNER");
    bc_print_str_ln("             4 FOR LOWER RIGHT HAND CORNER");
    bc_print_ln();
    bc_print_str_ln("AT THE START OF THE GAME, YOU WILL BE ASKED FOR THE NAMES");
    bc_print_str_ln("OF YOUR PLAYERS.  THEY ARE ENTERED IN THE ORDER: ");
    bc_print_str_ln("LEFT WING, CENTER, RIGHT WING, LEFT DEFENSE,");
    bc_print_str_ln("RIGHT DEFENSE, GOALKEEPER.  ANY OTHER INPUT REQUIRED WILL");
    bc_print_str_ln("HAVE EXPLANATORY INSTRUCTIONS.");
}

/*
 * print_bells - Print bell characters for goal celebration
 * @count: Number of bells to print
 * Original BASIC used CHR$(7) for audible bell
 */
static void print_bells(int count) {
    for (int i = 1; i <= count; i++) {
        bc_print_str("\007");  /* ASCII bell character */
    }
    bc_print_ln();
}

/*
 * run_game - Main game loop
 * Handles all game logic from setup through final scoring summary
 */
static void run_game(void) {
    const char *c_str;  /* Input string buffer */
    char r_str[64];     /* Referee name */
    int t6;             /* Game length in minutes */
    int c;              /* Current team with puck (1=A, 2=B) */
    int p;              /* Number of passes */
    int s;              /* Shot type */
    int a;              /* Target area */
    int a1;             /* Goalie's guess area */
    int a2;             /* Rebound check */
    int s1;             /* Save type */
    int g, g1, g2;      /* Goal scorer and assisters */
    int z, z1;          /* Shot difficulty modifiers */
    int i, j, n;        /* Loop counters */
    int l;              /* Current minute of play */

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Initialize arrays */
    for (i = 0; i <= 20; i++) h[i] = 0;
    for (i = 0; i <= 5; i++) {
        t[i] = 0;
        t1[i] = 0;
        t2[i] = 0;
        t3[i] = 0;
    }
    s2 = 0;
    s3 = 0;

    /* Title banner */
    bc_tab(33);
    bc_print_str_ln("HOCKEY");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Ask for instructions */
line_50:
    bc_print_str("WOULD YOU LIKE THE INSTRUCTIONS");
    c_str = bc_input_str_default();
    bc_print_ln();

    if (strcmp(c_str, "NO") == 0) goto line_90;
    if (strcmp(c_str, "YES") == 0) {
        print_instructions();
        goto line_90;
    }
    bc_print_str_ln("ANSWER YES OR NO!!");
    goto line_50;

line_90:
    /* Get team names - BASIC uses INPUT A$(7),B$(7) for two values */
    bc_print_str("ENTER THE TWO TEAMS");
    c_str = bc_input_str_default();
    strncpy(a_str[7], c_str, 63);
    a_str[7][63] = '\0';
    c_str = bc_input_str_default();
    strncpy(b_str[7], c_str, 63);
    b_str[7][63] = '\0';
    bc_print_ln();

    /* Get game length */
line_110:
    bc_print_str("ENTER THE NUMBER OF MINUTES IN A GAME");
    t6 = (int)bc_input_num_default();
    bc_print_ln();
    if (t6 < 1) goto line_110;

    /* Enter Team A roster */
    bc_print_str("WOULD THE ");
    bc_print_str(a_str[7]);
    bc_print_str_ln(" COACH ENTER HIS TEAM");
    bc_print_ln();

    for (i = 1; i <= 6; i++) {
        bc_print_str("PLAYER");
        bc_print_num_semi(i);
        c_str = bc_input_str_default();
        strncpy(a_str[i], c_str, 63);
        a_str[i][63] = '\0';
    }
    bc_print_ln();

    /* Enter Team B roster */
    bc_print_str("WOULD THE ");
    bc_print_str(b_str[7]);
    bc_print_str_ln(" COACH DO THE SAME");
    bc_print_ln();

    for (i = 1; i <= 6; i++) {
        bc_print_str("PLAYER");
        bc_print_num_semi(i);
        c_str = bc_input_str_default();
        strncpy(b_str[i], c_str, 63);
        b_str[i][63] = '\0';
    }
    bc_print_ln();

    /* Enter referee */
    bc_print_str("INPUT THE REFEREE FOR THIS GAME");
    c_str = bc_input_str_default();
    strncpy(r_str, c_str, 63);
    r_str[63] = '\0';

    /* Display starting lineups */
    bc_print_ln();
    bc_tab(10);
    bc_print_str(a_str[7]);
    bc_print_str_ln(" STARTING LINEUP");
    for (i = 1; i <= 6; i++) {
        bc_print_str_ln(a_str[i]);
    }

    bc_print_ln();
    bc_tab(10);
    bc_print_str(b_str[7]);
    bc_print_str_ln(" STARTING LINEUP");
    for (i = 1; i <= 6; i++) {
        bc_print_str_ln(b_str[i]);
    }
    bc_print_ln();

    /* Announce game start */
    bc_print_str_ln("WE'RE READY FOR TONIGHTS OPENING FACE-OFF.");
    bc_print_str(r_str);
    bc_print_str(" WILL DROP THE PUCK BETWEEN ");
    bc_print_str(a_str[2]);  /* Centers take face-off */
    bc_print_str(" AND ");
    bc_print_str_ln(b_str[2]);

    /*
     * Main Game Loop - One iteration per minute of play
     * Each minute involves a face-off, optional passes, and a shot attempt
     */
    for (l = 1; l <= t6; l++) {
        if (l > 1) {
            bc_print_str_ln("AND WE'RE READY FOR THE FACE-OFF");
        }

        /* Random face-off: determine which team gets puck control */
line_260:
        c = bc_int(2 * bc_rnd()) + 1;  /* 1 or 2 */
        if (c == 1) {
            bc_print_str(a_str[7]);
            bc_print_str_ln(" HAS CONTROL OF THE PUCK");
        } else {
            bc_print_str(b_str[7]);
            bc_print_str_ln(" HAS CONTROL.");
        }

        /* Get number of passes (0-3) */
line_290:
        bc_print_str("PASS");
        p = (int)bc_input_num_default();
        for (n = 1; n <= 3; n++) h[n] = 0;

        if (p < 0) goto line_290;
        if (p > 3) goto line_290;

        /*
         * Generate random player involvement for passing play
         * H(J) array stores player indices (1-5, skaters only)
         * Ensures no duplicate consecutive players
         */
line_310:
        for (j = 1; j <= (p + 2); j++) {
            h[j] = bc_int(5 * bc_rnd()) + 1;
        }

        /* Check for duplicate players - regenerate if found */
        if (h[j-1] == h[j-2]) goto line_310;
        if (p + 2 >= 3) {
            if (h[j-1] == h[j-3]) goto line_310;
            if (h[j-2] == h[j-3]) goto line_310;
        }

        /* No passes - direct shot */
        if (p == 0) {
            /* Get shot type for direct shot */
line_360:
            bc_print_str("SHOT");
            s = (int)bc_input_num_default();
            if (s < 1) goto line_360;
            if (s > 4) goto line_360;

            /* Set up scorer (no assists on direct shot) */
            if (c == 1) {
                bc_print_str(a_str[h[j-1]]);
                g = h[j-1];
                g1 = 0;
                g2 = 0;
            } else {
                bc_print_str(b_str[h[j-1]]);
                g = h[j-1];
                g1 = 0;
                g2 = 0;
            }

            /* Print shot description and set difficulty */
            switch (s) {
                case 1:
                    bc_print_str_ln(" LET'S A BOOMER GO FROM THE RED LINE!!");
                    z = 10;
                    break;
                case 2:
                    bc_print_str_ln(" FLIPS A WRISTSHOT DOWN THE ICE");
                    z = 10;
                    break;
                case 3:
                    bc_print_str_ln(" BACKHANDS ONE IN ON THE GOALTENDER");
                    z = 25;
                    break;
                case 4:
                    bc_print_str_ln(" SNAPS A LONG FLIP SHOT");
                    z = 17;
                    break;
            }
            goto line_890;
        }

        /*
         * Passing plays - complexity varies with pass count
         * More passes = more elaborate play descriptions
         */
        if (c == 1) {
            /* Team A passing plays */
            switch (p) {
                case 1:
                    bc_print_str(a_str[h[j-2]]);
                    bc_print_str(" LEADS ");
                    bc_print_str(a_str[h[j-1]]);
                    bc_print_str_ln(" WITH A PERFECT PASS.");
                    bc_print_str(a_str[h[j-1]]);
                    bc_print_str_ln(" CUTTING IN!!!");
                    g = h[j-1];
                    g1 = h[j-2];
                    g2 = 0;
                    z1 = 3;
                    break;
                case 2:
                    bc_print_str(a_str[h[j-2]]);
                    bc_print_str(" GIVES TO A STREAKING ");
                    bc_print_str_ln(a_str[h[j-1]]);
                    bc_print_str(a_str[h[j-3]]);
                    bc_print_str(" COMES DOWN ON ");
                    bc_print_str(b_str[5]);
                    bc_print_str(" AND ");
                    bc_print_str_ln(b_str[4]);
                    g = h[j-3];
                    g1 = h[j-1];
                    g2 = h[j-2];
                    z1 = 2;
                    break;
                case 3:
                    bc_print_str_ln("OH MY GOD!! A ' 4 ON 2 ' SITUATION");
                    bc_print_str(a_str[h[j-3]]);
                    bc_print_str(" LEADS ");
                    bc_print_str_ln(a_str[h[j-2]]);
                    bc_print_str(a_str[h[j-2]]);
                    bc_print_str_ln(" IS WHEEELING THROUGH CENTER.");
                    bc_print_str(a_str[h[j-2]]);
                    bc_print_str(" GIVES AND GOES WITH ");
                    bc_print_str_ln(a_str[h[j-1]]);
                    bc_print_str_ln("PRETTY PASSING!");
                    bc_print_str(a_str[h[j-1]]);
                    bc_print_str(" DROPS IT TO ");
                    bc_print_str_ln(a_str[h[j-4]]);
                    g = h[j-4];
                    g1 = h[j-1];
                    g2 = h[j-2];
                    z1 = 1;
                    break;
            }
        } else {
            /* Team B passing plays */
            switch (p) {
                case 1:
                    bc_print_str(b_str[h[j-1]]);
                    bc_print_str(" HITS ");
                    bc_print_str(b_str[h[j-2]]);
                    bc_print_str_ln(" FLYING DOWN THE LEFT SIDE");
                    g = h[j-2];
                    g1 = h[j-1];
                    g2 = 0;
                    z1 = 3;
                    break;
                case 2:
                    bc_print_str_ln("IT'S A ' 3 ON 2 '!");
                    bc_print_str("ONLY ");
                    bc_print_str(a_str[4]);
                    bc_print_str(" AND ");
                    bc_print_str(a_str[5]);
                    bc_print_str_ln(" ARE BACK.");
                    bc_print_str(b_str[h[j-2]]);
                    bc_print_str(" GIVES OFF TO ");
                    bc_print_str_ln(b_str[h[j-1]]);
                    bc_print_str(b_str[h[j-1]]);
                    bc_print_str(" DROPS TO ");
                    bc_print_str_ln(b_str[h[j-3]]);
                    g = h[j-3];
                    g1 = h[j-1];
                    g2 = h[j-2];
                    z1 = 2;
                    break;
                case 3:
                    bc_print_str_ln(" A ' 3 ON 2 ' WITH A ' TRAILER '!");
                    bc_print_str(b_str[h[j-4]]);
                    bc_print_str(" GIVES TO ");
                    bc_print_str(b_str[h[j-2]]);
                    bc_print_str_ln(" WHO SHUFFLES IT OFF TO");
                    bc_print_str(b_str[h[j-1]]);
                    bc_print_str_ln(" WHO FIRES A WING TO WING PASS TO ");
                    bc_print_str(b_str[h[j-3]]);
                    bc_print_str_ln(" AS HE CUTS IN ALONE!!");
                    g = h[j-3];
                    g1 = h[j-1];
                    g2 = h[j-2];
                    z1 = 1;
                    break;
            }
        }

        /* Get shot type after passing play */
line_770:
        bc_print_str("SHOT");
        s = (int)bc_input_num_default();
        if (s > 4) goto line_770;
        if (s < 1) goto line_770;

        /* Print shooter name and shot description */
        if (c == 1) {
            bc_print_str(a_str[g]);
        } else {
            bc_print_str(b_str[g]);
        }

        switch (s) {
            case 1:
                bc_print_str_ln(" LET'S A BIG SLAP SHOT GO!!");
                z = 4 + z1;
                break;
            case 2:
                bc_print_str_ln(" RIPS A WRIST SHOT OFF");
                z = 2 + z1;
                break;
            case 3:
                bc_print_str_ln(" GETS A BACKHAND OFF");
                z = 3 + z1;
                break;
            case 4:
                bc_print_str_ln(" SNAPS OFF A SNAP SHOT");
                z = 2 + z1;
                break;
        }

        /*
         * Shot resolution section
         * Player chooses target area, goalie randomly picks area to cover
         */
line_890:
        bc_print_str("AREA");
        a = (int)bc_input_num_default();
        if (a < 1) goto line_890;
        if (a > 4) goto line_890;

        /* Track shots on net */
        if (c == 1) {
            s2++;
        } else {
            s3++;
        }

        /* Goalie picks random area to defend */
        a1 = bc_int(4 * bc_rnd()) + 1;
        if (a != a1) goto line_1200;  /* Goalie guessed wrong - potential goal */

        /*
         * Goal determination when shot is on target
         * Random roll divided by difficulty factor (z)
         * If evenly divisible, goalie saves; otherwise goal
         */
line_940:
        h[20] = bc_int(100 * bc_rnd()) + 1;
        if (bc_int((double)h[20] / z) == (double)h[20] / z) {
            /* Save with potential rebound */
            a2 = bc_int(100 * bc_rnd()) + 1;
            if (bc_int((double)a2 / 4) == (double)a2 / 4) {
                /* Rebound - try again */
                if (c == 1) {
                    bc_print_str("SAVE ");
                    bc_print_str(b_str[6]);
                    bc_print_str_ln(" --  REBOUND");
                } else {
                    bc_print_str("SAVE ");
                    bc_print_str(a_str[6]);
                    bc_print_str_ln(" --  FOLLOW UP");
                }
                goto line_940;
            }
            goto line_1200;  /* Clean save */
        }

        /* GOAL SCORED! */
        if (c == 1) {
            bc_print_str("GOAL ");
            bc_print_str_ln(a_str[7]);
            h[9]++;  /* Team A goal count */
        } else {
            bc_print_str("SCORE ");
            bc_print_str_ln(b_str[7]);
            h[8]++;  /* Team B goal count */
        }

        /* Goal celebration bells */
        print_bells(25);

        /* Display current score */
        bc_print_str("SCORE: ");
        if (h[8] > h[9]) {
            bc_print_str(b_str[7]);
            bc_print_str(":");
            bc_print_num_comma(h[8]);
            bc_print_str(a_str[7]);
            bc_print_str(":");
            bc_print_num_ln(h[9]);
        } else {
            bc_print_str(a_str[7]);
            bc_print_str(":");
            bc_print_num_comma(h[9]);
            bc_print_str(b_str[7]);
            bc_print_str(":");
            bc_print_num_ln(h[8]);
        }

        /* Record goal and assists */
        if (c == 1) {
            bc_print_str("GOAL SCORED BY: ");
            bc_print_str_ln(a_str[g]);
            if (g1 == 0) {
                bc_print_str_ln(" UNASSISTED.");
            } else if (g2 == 0) {
                bc_print_str(" ASSISTED BY: ");
                bc_print_str_ln(a_str[g1]);
            } else {
                bc_print_str(" ASSISTED BY: ");
                bc_print_str(a_str[g1]);
                bc_print_str(" AND ");
                bc_print_str_ln(a_str[g2]);
            }
            t[g]++;
            t1[g1]++;
            t1[g2]++;
        } else {
            bc_print_str("GOAL SCORED BY: ");
            bc_print_str(b_str[g]);
            if (g1 == 0) {
                bc_print_str_ln(" UNASSISTED");
            } else if (g2 == 0) {
                bc_print_str(" ASSISTED BY: ");
                bc_print_str_ln(b_str[g1]);
            } else {
                bc_print_str(" ASSISTED BY: ");
                bc_print_str(b_str[g1]);
                bc_print_str(" AND ");
                bc_print_str_ln(b_str[g2]);
            }
            t2[g]++;
            t3[g1]++;
            t3[g2]++;
        }
        continue;  /* Next minute */

        /*
         * Save descriptions - goalie stopped the shot
         * Random selection of colorful save descriptions
         */
line_1200:
        s1 = bc_int(6 * bc_rnd()) + 1;

        if (c == 1) {
            /* Team A shooting, Team B goalie saves */
            switch (s1) {
                case 1:
                    bc_print_str("KICK SAVE AND A BEAUTY BY ");
                    bc_print_str_ln(b_str[6]);
                    bc_print_str("CLEARED OUT BY ");
                    bc_print_str_ln(b_str[3]);
                    goto line_260;  /* Face-off */
                case 2:
                    bc_print_str("WHAT A SPECTACULAR GLOVE SAVE BY ");
                    bc_print_str_ln(b_str[6]);
                    bc_print_str("AND ");
                    bc_print_str(b_str[6]);
                    bc_print_str_ln(" GOLFS IT INTO THE CROWD");
                    break;  /* Face-off in zone */
                case 3:
                    bc_print_str("SKATE SAVE ON A LOW STEAMER BY ");
                    bc_print_str_ln(b_str[6]);
                    goto line_260;
                case 4:
                    bc_print_str("PAD SAVE BY ");
                    bc_print_str(b_str[6]);
                    bc_print_str_ln(" OFF THE STICK");
                    bc_print_str("OF ");
                    bc_print_str(a_str[g]);
                    bc_print_str(" AND ");
                    bc_print_str(b_str[6]);
                    bc_print_str_ln(" COVERS UP");
                    break;
                case 5:
                    bc_print_str("WHISTLES ONE OVER THE HEAD OF ");
                    bc_print_str_ln(b_str[6]);
                    goto line_260;
                case 6:
                    bc_print_str(b_str[6]);
                    bc_print_str_ln(" MAKES A FACE SAVE!! AND HE IS HURT");
                    bc_print_str("THE DEFENSEMAN ");
                    bc_print_str(b_str[5]);
                    bc_print_str_ln(" COVERS UP FOR HIM");
                    break;
            }
        } else {
            /* Team B shooting, Team A goalie saves */
            switch (s1) {
                case 1:
                    bc_print_str("STICK SAVE BY ");
                    bc_print_str_ln(a_str[6]);
                    bc_print_str("AND CLEARED OUT BY ");
                    bc_print_str_ln(a_str[4]);
                    goto line_260;
                case 2:
                    bc_print_str("OH MY GOD!! ");
                    bc_print_str(b_str[g]);
                    bc_print_str_ln(" RATTLES ONE OFF THE POST");
                    bc_print_str("TO THE RIGHT OF ");
                    bc_print_str(a_str[6]);
                    bc_print_str(" AND ");
                    bc_print_str(a_str[6]);
                    bc_print_str_ln(" COVERS ON THE LOOSE PUCK!");
                    break;
                case 3:
                    bc_print_str("SKATE SAVE BY ");
                    bc_print_str_ln(a_str[6]);
                    bc_print_str(a_str[6]);
                    bc_print_str_ln(" WHACKS THE LOOSE PUCK INTO THE STANDS");
                    break;
                case 4:
                    bc_print_str("STICK SAVE BY ");
                    bc_print_str(a_str[6]);
                    bc_print_str_ln(" AND HE CLEARS IT OUT HIMSELF");
                    goto line_260;
                case 5:
                    bc_print_str("KICKED OUT BY ");
                    bc_print_str_ln(a_str[6]);
                    bc_print_str_ln("AND IT REBOUNDS ALL THE WAY TO CENTER ICE");
                    goto line_260;
                case 6:
                    bc_print_str("GLOVE SAVE ");
                    bc_print_str(a_str[6]);
                    bc_print_str_ln(" AND HE HANGS ON");
                    break;
            }
        }
    }  /* End main game loop */

    /* End of game - siren */
    print_bells(30);
    bc_print_str_ln("THAT'S THE SIREN");

    /* Final score */
    bc_print_ln();
    bc_tab(15);
    bc_print_str_ln("FINAL SCORE:");
    if (h[8] > h[9]) {
        bc_print_str(b_str[7]);
        bc_print_str(":");
        bc_print_num_comma(h[8]);
        bc_print_str(a_str[7]);
        bc_print_str(":");
        bc_print_num_ln(h[9]);
    } else {
        bc_print_str(a_str[7]);
        bc_print_str(":");
        bc_print_num_comma(h[9]);
        bc_print_str(b_str[7]);
        bc_print_str(":");
        bc_print_num_ln(h[8]);
    }

    /* Scoring summary - Team A */
    bc_print_ln();
    bc_tab(10);
    bc_print_str_ln("SCORING SUMMARY");
    bc_print_ln();
    bc_tab(25);
    bc_print_str_ln(a_str[7]);
    bc_tab(5);
    bc_print_str("NAME");
    bc_tab(20);
    bc_print_str("GOALS");
    bc_tab(35);
    bc_print_str_ln("ASSISTS");
    bc_tab(5);
    bc_print_str("----");
    bc_tab(20);
    bc_print_str("-----");
    bc_tab(35);
    bc_print_str_ln("-------");
    for (i = 1; i <= 5; i++) {
        bc_tab(5);
        bc_print_str(a_str[i]);
        bc_tab(21);
        bc_print_num_semi(t[i]);
        bc_tab(36);
        bc_print_num_ln(t1[i]);
    }
    bc_print_ln();

    /* Scoring summary - Team B */
    bc_tab(25);
    bc_print_str_ln(b_str[7]);
    bc_tab(5);
    bc_print_str("NAME");
    bc_tab(20);
    bc_print_str("GOALS");
    bc_tab(35);
    bc_print_str_ln("ASSISTS");
    bc_tab(5);
    bc_print_str("----");
    bc_tab(20);
    bc_print_str("-----");
    bc_tab(35);
    bc_print_str_ln("-------");
    for (i = 1; i <= 5; i++) {
        bc_tab(5);
        bc_print_str(b_str[i]);
        bc_tab(21);
        bc_print_num_semi(t2[i]);
        bc_tab(36);
        bc_print_num_ln(t3[i]);
    }
    bc_print_ln();

    /* Shots on net */
    bc_print_str_ln("SHOTS ON NET");
    bc_print_str(a_str[7]);
    bc_print_str(":");
    bc_print_num_ln(s2);
    bc_print_str(b_str[7]);
    bc_print_str(":");
    bc_print_num_ln(s3);

    basic_compat_cleanup();
}

/*
 * rnd_test_mode - Generate random numbers for compatibility testing
 * @count: Number of random values to generate
 * Used to verify RNG matches original BASIC implementation
 */
static void rnd_test_mode(int count) {
    basic_compat_init(72);
    for (int i = 0; i < count; i++) {
        bc_print_num_ln(bc_rnd());
    }
    basic_compat_cleanup();
}

/*
 * main - Entry point
 * Supports --rnd-test mode for RNG verification
 */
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
