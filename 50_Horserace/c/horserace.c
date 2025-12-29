/*
 * Horserace - C Port
 * From "BASIC Computer Games" by David Ahl (1978)
 *
 * A horse racing betting simulation for up to 10 players.
 * Each race features 8 horses with randomized odds based on their
 * randomly-generated "speed ratings". Players place bets on horses,
 * then watch an ASCII race where horses move down the screen.
 *
 * Game Flow:
 * 1. Enter number of bettors and their names
 * 2. Display horses with their odds (randomized each race)
 * 3. Each player bets on a horse (number) with an amount (< $100,000)
 * 4. Race animates with horses shown by number, moving down screen
 * 5. First horse to position 28 wins
 * 6. Winning bettors receive payout based on odds
 * 7. Option to play again
 *
 * Race Mechanics:
 * - Each horse has a "speed rating" D(i) from 1-10 (random)
 * - Odds are calculated as total_ratings / horse_rating
 * - Movement per turn is 1-7 spaces based on random roll vs odds threshold
 * - Better horses (higher D value) have lower odds and move faster on average
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basic_compat.h"

/* Maximum number of bettors */
#define MAX_PLAYERS 10

/* Number of horses in each race */
#define NUM_HORSES 8

/* Race track length - first to position 28 wins */
#define FINISH_LINE 28

/*
 * Global Game State
 * Arrays use 1-based indexing to match BASIC conventions
 */

/* Player names - W$(1..C) */
static char w_str[MAX_PLAYERS + 1][64];

/* Horse names - V$(1..8) */
static const char *v_str[NUM_HORSES + 1] = {
    "",            /* Index 0 unused */
    "JOE MAW",
    "L.B.J.",
    "MR.WASHBURN",
    "MISS KAREN",
    "JOLLY",
    "HORSE",
    "JELLY DO NOT",
    "MIDNIGHT"
};

/* Horse speed ratings - D(1..8) - determines odds and movement */
static int d[NUM_HORSES + 1];

/* Horse positions in race - S(1..8) - cumulative distance */
static int s[NUM_HORSES + 1];

/* Player bets - Q(j) = horse number, P(j) = bet amount */
static int q[MAX_PLAYERS + 1];
static double p[MAX_PLAYERS + 1];

/* Race position order - M(1..8) - indices sorted by position (1=last, 8=first) */
static int m[NUM_HORSES + 1];

/* Horse movement for current turn - Y(1..8) */
static int y[NUM_HORSES + 1];

/*
 * print_instructions - Display game instructions
 * Explains betting limits and race display format
 */
static void print_instructions(void) {
    bc_print_str_ln("UP TO 10 MAY PLAY.  A TABLE OF ODDS WILL BE PRINTED.  YOU");
    bc_print_str_ln("MAY BET ANY + AMOUNT UNDER 100000 ON ONE HORSE.");
    bc_print_str_ln("DURING THE RACE, A HORSE WILL BE SHOWN BY ITS");
    bc_print_str_ln("NUMBER.  THE HORSES RACE DOWN THE PAPER!");
    bc_print_ln();
}

/*
 * calculate_movement - Determine horse movement based on random roll vs odds
 * @horse_num: Index of horse (1-8)
 * @r: Total of all horse speed ratings (for odds calculation)
 *
 * The horse's odds threshold (s) affects movement:
 * - Lower odds (better horse) = higher threshold = more likely to move further
 * - Random roll 1-100 compared against thresholds derived from odds
 * - Movement ranges from 1 (slow) to 7 (fast)
 */
static int calculate_movement(int horse_num, int r) {
    int roll, threshold;

    roll = bc_int(100 * bc_rnd()) + 1;

    /* Very slow start - roll under 10 */
    if (roll < 10) {
        return 1;
    }

    /* Calculate threshold based on odds (rounded) */
    threshold = bc_int((double)r / d[horse_num] + 0.5);

    /* Movement based on roll vs progressive thresholds */
    if (roll < threshold + 17) return 2;
    if (roll < threshold + 37) return 3;
    if (roll < threshold + 57) return 4;
    if (roll < 77 + threshold) return 5;
    if (roll < threshold + 92) return 6;

    /* Best movement */
    return 7;
}

/*
 * sort_horses_by_position - Bubble sort horses by current race position
 * Sorts M array so M(1) is last place and M(8) is first place
 * Uses S(M(i)) as the sort key (cumulative distance)
 */
static void sort_horses_by_position(void) {
    int i, l, temp;

    /* Bubble sort - ascending order by position */
    for (l = 1; l <= NUM_HORSES; l++) {
        for (i = 1; i <= NUM_HORSES - l; i++) {
            if (s[m[i]] < s[m[i + 1]]) {
                /* Swap */
                temp = m[i];
                m[i] = m[i + 1];
                m[i + 1] = temp;
            }
        }
    }
}

/*
 * display_race_line - Print one row of the race showing horse positions
 * Horses are displayed as their number at their relative vertical positions
 * Vertical gaps between horses show lead/trailing distances
 */
static void display_race_state(void) {
    int i, a, b, t;

    /* Find lead horse position for calculating finish */
    t = s[m[NUM_HORSES]];

    /* Print horses from back to front with appropriate spacing */
    for (i = 1; i <= NUM_HORSES; i++) {
        /* Calculate gap from previous horse */
        if (i == 1) {
            b = s[m[i]];  /* First horse, distance from start */
        } else {
            b = s[m[i]] - s[m[i - 1]];
        }

        /* Print blank lines for gap (but not past finish) */
        if (b != 0) {
            for (a = 1; a <= b; a++) {
                bc_print_ln();
                if (s[m[i]] > FINISH_LINE - 1) break;  /* Don't print past finish */
            }
        }

        /* Print horse number */
        bc_print_num_semi(m[i]);
    }

    /* Print remaining blank lines to finish if race not complete */
    for (a = 1; a <= FINISH_LINE - t; a++) {
        bc_print_ln();
    }

    /* Print finish line marker */
    bc_print_str("XXXXFINISHXXXX");
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("---------------------------------------------");
    bc_print_ln();
}

/*
 * run_game - Main game loop
 * Handles setup, betting, race simulation, and payouts
 */
static void run_game(void) {
    const char *x_str;   /* Input string buffer */
    int c;               /* Number of bettors */
    int r;               /* Total of all horse speed ratings */
    int a, i, j, n;      /* Loop counters */
    int t;               /* Lead horse position */
    int z9;              /* Place counter for results */

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Title banner */
    bc_tab(31);
    bc_print_str_ln("HORSERACE");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Welcome message */
    bc_print_str_ln("WELCOME TO SOUTH PORTLAND HIGH RACETRACK");
    bc_print_str_ln("                      ...OWNED BY LAURIE CHEVALIER");

    /* Ask for instructions */
    bc_print_str("DO YOU WANT DIRECTIONS");
    x_str = bc_input_str_default();
    if (strcmp(x_str, "NO") != 0) {
        print_instructions();
    }

line_320:
    /* Get number of bettors */
    bc_print_str("HOW MANY WANT TO BET");
    c = (int)bc_input_num_default();

    /* Get bettor names */
    bc_print_str_ln("WHEN ? APPEARS,TYPE NAME");
    for (a = 1; a <= c; a++) {
        x_str = bc_input_str_default();
        strncpy(w_str[a], x_str, 63);
        w_str[a][63] = '\0';
    }

line_380:
    bc_print_ln();

    /* Initialize race - reset horse positions */
    for (i = 1; i <= NUM_HORSES; i++) {
        s[i] = 0;
    }

    /* Generate random speed ratings for each horse (1-10) */
    r = 0;
    for (a = 1; a <= NUM_HORSES; a++) {
        d[a] = bc_int(10 * bc_rnd()) + 1;
        r += d[a];  /* Accumulate total for odds calculation */
    }

    /* Display odds table */
    bc_print_str("HORSE");
    bc_print_str("\t\t");
    bc_print_str("NUMBER");
    bc_print_str("\t");
    bc_print_str_ln("ODDS");
    bc_print_ln();

    for (n = 1; n <= NUM_HORSES; n++) {
        bc_print_str(v_str[n]);
        bc_print_str("\t\t");
        bc_print_num_comma(n);
        bc_print_num_semi((double)r / d[n]);
        bc_print_str_ln(":1");
    }

    bc_print_str_ln("--------------------------------------------------");

    /* Collect bets from all players */
    bc_print_str_ln("PLACE YOUR BETS...HORSE # THEN AMOUNT");
    for (j = 1; j <= c; j++) {
line_630:
        bc_print_str(w_str[j]);
        q[j] = (int)bc_input_num_default();
        p[j] = bc_input_num_default();

        /* Validate bet amount */
        if (p[j] < 1 || p[j] >= 100000) {
            bc_print_str_ln("  YOU CAN'T DO THAT!");
            goto line_630;
        }
    }

    /*
     * Main Race Loop
     * Each iteration moves all horses and displays updated positions
     * Continue until lead horse crosses finish line (position >= 28)
     */
    bc_print_ln();

line_720:
    /* Print starting gate */
    bc_print_str_ln("1 2 3 4 5 6 7 8");
    bc_print_str_ln("XXXXSTARTXXXX");

    /* Initialize position tracking array */
    for (i = 1; i <= NUM_HORSES; i++) {
        m[i] = i;

        /* Calculate movement for this turn */
        y[m[i]] = calculate_movement(i, r);
    }

    /* Update cumulative positions */
    for (i = 1; i <= NUM_HORSES; i++) {
        s[m[i]] = s[m[i]] + y[m[i]];
    }

    /* Sort horses by current position for display */
    sort_horses_by_position();

    /* Display current race state */
    display_race_state();

    /* Check if race is over (lead horse past finish) */
    t = s[m[NUM_HORSES]];
    if (t < FINISH_LINE) {
        goto line_720;  /* Continue racing */
    }

    /*
     * Race Complete - Display Results
     */
    bc_print_str_ln("THE RACE RESULTS ARE:");
    z9 = 1;

    /* Print finishing order (M(8) is winner, M(1) is last) */
    for (i = NUM_HORSES; i >= 1; i--) {
        int f = m[i];
        bc_print_ln();
        bc_print_num_semi(z9);
        bc_print_str("PLACE HORSE NO.");
        bc_print_num_comma(f);
        bc_print_str("AT ");
        bc_print_num_semi((double)r / d[f]);
        bc_print_str_ln(":1");
        z9++;
    }

    /* Pay out winners */
    for (j = 1; j <= c; j++) {
        if (q[j] == m[NUM_HORSES]) {
            /* This player bet on the winner */
            n = q[j];
            bc_print_ln();
            bc_print_str(w_str[j]);
            bc_print_str(" WINS $");
            bc_print_num_ln(((double)r / d[n]) * p[j]);
        }
    }

    /* Ask about another race */
    bc_print_str_ln("DO YOU WANT TO BET ON THE NEXT RACE ?");
    bc_print_str("YES OR NO");
    x_str = bc_input_str_default();
    if (strcmp(x_str, "YES") == 0) {
        goto line_380;  /* New race with same players */
    }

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
