/*
 * Mastermind II - C Port
 * Original BASIC by Steve North
 * From "BASIC Computer Games" by David Ahl
 *
 * A code-breaking game where the player tries to guess the computer's
 * secret color combination, then the computer tries to guess the player's.
 *
 * C port using the Altair-C-Basic compatibility layer for
 * 100% output compatibility with the original BASIC version.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basic_compat.h"

/* Maximum array sizes */
#define MAX_POSITIONS 10
#define MAX_POSSIBILITIES 10000

/* Global variables matching BASIC program */
static int c9;                      /* Number of colors */
static int p9;                      /* Number of positions */
static int r9;                      /* Number of rounds */
static int p;                       /* Total possibilities */
static int h;                       /* Human score */
static int c;                       /* Computer score */
static int q[MAX_POSITIONS + 1];    /* Q(P9) - current combination being built */
static int ss[11][3];               /* S(10,2) - saved guesses for board display */
static char ss_str[11][MAX_POSITIONS + 1]; /* S$(10) - saved guess strings */
static char a_str[MAX_POSITIONS + 1];  /* A$(P9) - actual answer */
static char g_str[MAX_POSITIONS + 1];  /* G$(P9) - current guess */
static char h_str[MAX_POSITIONS + 1];  /* H$(P9) - computer's guess */
static int ii[MAX_POSSIBILITIES + 1];  /* I(P) - possibility elimination array */
static const char *l_str = "BWRGOYPT"; /* L$ - color letters */
static int b, w;                    /* Blacks and whites count */
static int r;                       /* Current round */
static int m;                       /* Move counter */
static int g_val;                   /* Computer's guess number */
static int b1, w1;                  /* Human-reported blacks and whites */

/* Color names */
static const char *color_names[] = {
    "", "BLACK", "WHITE", "RED", "GREEN", "ORANGE", "YELLOW", "PURPLE", "TAN"
};

/* Forward declarations */
static void sub_3000(void);     /* Initialize Q to zeros */
static void sub_3500(void);     /* Increment Q */
static void sub_4000(void);     /* Convert Q to A$ */
static void sub_4500(void);     /* Get blacks and whites */
static void sub_5000(void);     /* Print score */
static void sub_5040(void);     /* Print final score */
static void sub_5500(void);     /* Convert Q to G$ */
static void sub_6000(void);     /* Convert Q to H$ */
static void sub_6500(void);     /* Copy H$ to G$ */

static void run_game(void) {
    int x, y;
    int aa;                     /* Random combination number */
    char x_str[256];            /* Input buffer */
    const char *input;
    int valid;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 2-6: Title */
    bc_tab(30); bc_print_str_ln("MASTERMIND");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 80-130: Get game parameters */
    c9 = (int)bc_input_num("NUMBER OF COLORS");
    if (c9 > 8) {
        bc_print_str_ln("NO MORE THAN 8, PLEASE!");
        c9 = 8;
    }
    p9 = (int)bc_input_num("NUMBER OF POSITIONS");
    r9 = (int)bc_input_num("NUMBER OF ROUNDS");

    /* Line 120: Calculate total possibilities */
    p = 1;
    for (x = 1; x <= p9; x++) {
        p = p * c9;
    }
    bc_print_str("TOTAL POSSIBILITIES ="); bc_print_num_ln((double)p);

    /* Line 140: Initialize scores */
    h = 0;
    c = 0;

    /* Line 170-250: Print color legend */
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("COLOR     LETTER");
    bc_print_str_ln("=====     ======");
    for (x = 1; x <= c9; x++) {
        bc_print_str(color_names[x]);
        bc_tab(13);
        char ch[2];
        ch[0] = l_str[x - 1];
        ch[1] = '\0';
        bc_print_str_ln(ch);
    }
    bc_print_ln();

    /* Line 260-1150: Main game loop */
    for (r = 1; r <= r9; r++) {
        bc_print_ln();
        bc_print_str("ROUND NUMBER"); bc_print_num_semi((double)r);
        bc_print_str_ln("----");
        bc_print_ln();
        bc_print_str_ln("GUESS MY COMBINATION.");
        bc_print_ln();

        /* Line 310-360: Generate secret combination */
        aa = bc_int(p * bc_rnd() + 1);
        sub_3000();
        for (x = 1; x <= aa; x++) {
            sub_3500();
        }

        /* Line 370-620: Human guessing phase */
        for (m = 1; m <= 10; m++) {
line_380:
            bc_print_str("MOVE # "); bc_print_num_semi((double)m);
            bc_print_str(" GUESS ");
            input = bc_input_str_default();
            strcpy(x_str, input);

            /* Line 390: Check for BOARD command */
            if (strcmp(x_str, "BOARD") == 0) {
                /* Line 2000-2080: Print board */
                bc_print_ln();
                bc_print_str_ln("BOARD");
                bc_print_str_ln("MOVE     GUESS          BLACK     WHITE");
                for (int z = 1; z <= m - 1; z++) {
                    bc_print_num_semi((double)z);
                    bc_tab(9);
                    bc_print_str(ss_str[z]);
                    bc_tab(25);
                    bc_print_num_semi((double)ss[z][1]);
                    bc_tab(35);
                    bc_print_num_ln((double)ss[z][2]);
                }
                bc_print_ln();
                goto line_380;
            }

            /* Line 400: Check for QUIT command */
            if (strcmp(x_str, "QUIT") == 0) {
                /* Line 2500-2580: Quit routine */
                bc_print_str("QUITTER!  MY COMBINATION WAS: ");
                sub_4000();
                for (x = 1; x <= p9; x++) {
                    char ch[2];
                    ch[0] = a_str[x];
                    ch[1] = '\0';
                    bc_print_str(ch);
                }
                bc_print_ln();
                bc_print_str_ln("GOOD BYE");
                basic_compat_cleanup();
                return;
            }

            /* Line 410: Check length */
            if (bc_len(x_str) != p9) {
                bc_print_str_ln("BAD NUMBER OF POSITIONS.");
                goto line_380;
            }

            /* Line 420-490: Validate and parse guess */
            valid = 1;
            for (x = 1; x <= p9; x++) {
                int found = 0;
                char guess_ch = x_str[x - 1];
                for (y = 1; y <= c9; y++) {
                    if (guess_ch == l_str[y - 1]) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    bc_print_str("'");
                    char ch[2];
                    ch[0] = guess_ch;
                    ch[1] = '\0';
                    bc_print_str(ch);
                    bc_print_str_ln("' IS UNRECOGNIZED.");
                    valid = 0;
                    break;
                }
                g_str[x] = guess_ch;
            }
            if (!valid) {
                goto line_380;
            }
            g_str[p9 + 1] = '\0';

            /* Line 500-530: Get blacks and whites */
            sub_4000();
            sub_4500();

            /* Line 540: Check for win */
            if (b == p9) {
                bc_print_str("YOU GUESSED IT IN "); bc_print_num_semi((double)m);
                bc_print_str_ln(" MOVES!");
                goto line_640;
            }

            /* Line 550-600: Report results and save */
            bc_print_str("YOU HAVE "); bc_print_num_semi((double)b);
            bc_print_str(" BLACKS AND "); bc_print_num_semi((double)w);
            bc_print_str_ln(" WHITES.");

            strcpy(ss_str[m], x_str);
            ss[m][1] = b;
            ss[m][2] = w;
        }

        /* Line 620-627: Ran out of moves */
        bc_print_str_ln("YOU RAN OUT OF MOVES!  THAT'S ALL YOU GET!");
        sub_4000();
        bc_print_str("THE ACTUAL COMBINATION WAS: ");
        for (x = 1; x <= p9; x++) {
            char ch[2];
            ch[0] = a_str[x];
            ch[1] = '\0';
            bc_print_str(ch);
        }
        bc_print_ln();

line_640:
        h = h + m;
        sub_5000();

        /* Line 670-1130: Computer guessing phase */
        for (x = 1; x <= p; x++) {
            ii[x] = 1;
        }

        bc_print_str_ln("NOW I GUESS.  THINK OF A COMBINATION.");
        input = bc_input_str("HIT RETURN WHEN READY:");

        for (m = 1; m <= 10; m++) {
            sub_3000();

            /* Line 760-880: Find a valid guess */
            g_val = bc_int(p * bc_rnd() + 1);
            if (ii[g_val] == 1) {
                goto line_890;
            }

            /* Search forward */
            for (x = g_val; x <= p; x++) {
                if (ii[x] == 1) {
                    g_val = x;
                    goto line_890;
                }
            }

            /* Search backward */
            for (x = 1; x <= g_val; x++) {
                if (ii[x] == 1) {
                    g_val = x;
                    goto line_890;
                }
            }

            /* Line 850-870: No valid guess found */
            bc_print_str_ln("YOU HAVE GIVEN ME INCONSISTENT INFORMATION.");
            bc_print_str_ln("TRY AGAIN, AND THIS TIME PLEASE BE MORE CAREFUL.");
            sub_5000();
            goto line_660_continue;

line_890:
            /* Line 890-970: Make guess */
            for (x = 1; x <= g_val; x++) {
                sub_3500();
            }
            sub_6000();

            bc_print_str("MY GUESS IS: ");
            for (x = 1; x <= p9; x++) {
                char ch[2];
                ch[0] = h_str[x];
                ch[1] = '\0';
                bc_print_str(ch);
            }

            /* Line 980: Get response */
            bc_print_str("  BLACKS, WHITES ");
            input = bc_input_str_default();
            strcpy(x_str, input);

            /* Parse comma-separated input */
            int comma_pos = -1;
            for (int i = 0; x_str[i]; i++) {
                if (x_str[i] == ',') {
                    comma_pos = i;
                    x_str[i] = '\0';
                    break;
                }
            }
            b1 = (int)bc_val(x_str);
            w1 = 0;
            if (comma_pos >= 0) {
                w1 = (int)bc_val(&x_str[comma_pos + 1]);
            }

            /* Line 990: Check for win */
            if (b1 == p9) {
                bc_print_str("I GOT IT IN "); bc_print_num_semi((double)m);
                bc_print_str_ln(" MOVES!");
                goto line_1130;
            }

            /* Line 1000-1070: Eliminate possibilities */
            sub_3000();
            for (x = 1; x <= p; x++) {
                sub_3500();
                if (ii[x] == 0) {
                    continue;
                }
                sub_6500();
                sub_4000();
                sub_4500();
                if (b1 != b || w1 != w) {
                    ii[x] = 0;
                }
            }
        }

        /* Line 1090-1110: Computer ran out of moves */
        bc_print_str_ln("I USED UP ALL MY MOVES!");
        bc_print_str_ln("I GUESS MY CPU IS JUST HAVING AN OFF DAY.");
        goto line_1130;

line_1130:
        c = c + m;
        sub_5000();

line_660_continue:
        ;
    }

    /* Line 1160-1190: Game over */
    bc_print_str_ln("GAME OVER");
    bc_print_str_ln("FINAL SCORE:");
    sub_5040();

    basic_compat_cleanup();
}

/* GOSUB 3000 - Initialize Q to zeros */
static void sub_3000(void) {
    for (int s = 1; s <= p9; s++) {
        q[s] = 0;
    }
}

/* GOSUB 3500 - Increment Q (like counting in base c9) */
static void sub_3500(void) {
    int qq;

    /* Line 3522-3529: If all zeros, make all ones */
    if (q[1] == 0) {
        for (int s = 1; s <= p9; s++) {
            q[s] = 1;
        }
        return;
    }

    /* Line 3530-3580: Increment with carry */
    qq = 1;
    while (qq <= p9) {
        q[qq] = q[qq] + 1;
        if (q[qq] <= c9) {
            return;
        }
        q[qq] = 1;
        qq = qq + 1;
    }
}

/* GOSUB 4000 - Convert Q to A$ */
static void sub_4000(void) {
    for (int s = 1; s <= p9; s++) {
        a_str[s] = l_str[q[s] - 1];
    }
    a_str[p9 + 1] = '\0';
}

/* GOSUB 4500 - Get number of blacks and whites */
static void sub_4500(void) {
    int s, t, f;
    char g_copy[MAX_POSITIONS + 1];
    char a_copy[MAX_POSITIONS + 1];

    /* Make copies since we modify them */
    for (s = 1; s <= p9; s++) {
        g_copy[s] = g_str[s];
        a_copy[s] = a_str[s];
    }

    b = 0;
    w = 0;
    f = 0;

    /* Count blacks (exact position matches) */
    for (s = 1; s <= p9; s++) {
        if (g_copy[s] == a_copy[s]) {
            b = b + 1;
            g_copy[s] = (char)f;
            a_copy[s] = (char)(f + 1);
            f = f + 2;
        }
    }

    /* Count whites (right color, wrong position) */
    for (s = 1; s <= p9; s++) {
        if (g_copy[s] < ' ') continue;  /* Already matched */
        for (t = 1; t <= p9; t++) {
            if (g_copy[s] == a_copy[t]) {
                if (g_copy[t] == a_copy[t]) continue;  /* Would be a black */
                w = w + 1;
                a_copy[t] = (char)f;
                g_copy[s] = (char)(f + 1);
                f = f + 2;
                break;
            }
        }
    }
}

/* GOSUB 5000 - Print score */
static void sub_5000(void) {
    bc_print_str_ln("SCORE:");
    sub_5040();
}

/* GOSUB 5040 - Print score values only */
static void sub_5040(void) {
    bc_print_str("     COMPUTER "); bc_print_num_ln((double)c);
    bc_print_str("     HUMAN    "); bc_print_num_ln((double)h);
    bc_print_ln();
}

/* GOSUB 5500 - Convert Q to G$ */
static void sub_5500(void) {
    for (int s = 1; s <= p9; s++) {
        g_str[s] = l_str[q[s] - 1];
    }
    g_str[p9 + 1] = '\0';
}

/* GOSUB 6000 - Convert Q to H$ */
static void sub_6000(void) {
    for (int s = 1; s <= p9; s++) {
        h_str[s] = l_str[q[s] - 1];
    }
    h_str[p9 + 1] = '\0';
}

/* GOSUB 6500 - Copy H$ to G$ */
static void sub_6500(void) {
    for (int s = 1; s <= p9; s++) {
        g_str[s] = h_str[s];
    }
    g_str[p9 + 1] = '\0';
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

    run_game();
    return 0;
}
