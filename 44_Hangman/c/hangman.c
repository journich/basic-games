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

/* Word list from DATA statements */
static const char *words[] = {
    "GUM", "SIN", "FOR", "CRY", "LUG", "BYE", "FLY",
    "UGLY", "EACH", "FROM", "WORK", "TALK", "WITH", "SELF",
    "PIZZA", "THING", "FEIGN", "FIEND", "ELBOW", "FAULT", "DIRTY",
    "BUDGET", "SPIRIT", "QUAINT", "MAIDEN", "ESCORT", "PICKAX",
    "EXAMPLE", "TENSION", "QUININE", "KIDNEY", "REPLICA", "SLEEPER",
    "TRIANGLE", "KANGAROO", "MAHOGANY", "SERGEANT", "SEQUENCE",
    "MOUSTACHE", "DANGEROUS", "SCIENTIST", "DIFFERENT", "QUIESCENT",
    "MAGISTRATE", "ERRONEOUSLY", "LOUDSPEAKER", "PHYTOTOXIC",
    "MATRIMONIAL", "PARASYMPATHOMIMETIC", "THIGMOTROPISM"
};
#define N_WORDS 50

/* Global variables matching BASIC */
static char p[13][13];          /* Picture array P$(12,12) - 1-indexed */
static char l[21];              /* Letters of current word L$(20) - chars */
static char d[21];              /* Display letters D$(20) - guessed/dashes */
static char n[27][32];          /* Used letters N$(26) */
static int u[51];               /* Used words U(50) */
static int c_idx;               /* Word counter C (renamed to avoid conflict) */
static int m;                   /* Misses count */
static int l_len;               /* Length of current word L */
static int t1;                  /* Total guesses T1 */
static char a_str[256];         /* Current word A$ */
static char g_str[32];          /* Current guess G$ */
static char b_str[256];         /* Word guess B$ */
static char w_str[32];          /* Want another W$ */

/* Helper to print a single character */
static void print_char(char ch) {
    char buf[2];
    buf[0] = ch;
    buf[1] = '\0';
    bc_print_str(buf);
}

/* Initialize picture array */
static void init_picture(void) {
    int i, j;

    /* 70 - Clear picture */
    for (i = 1; i <= 12; i++) {
        for (j = 1; j <= 12; j++) {
            p[i][j] = ' ';
        }
    }

    /* 80 - Draw gallows post */
    for (i = 1; i <= 12; i++) {
        p[i][1] = 'X';
    }

    /* 90 - Draw gallows arm and noose */
    for (i = 1; i <= 7; i++) {
        p[1][i] = 'X';
    }
    p[2][7] = 'X';
}

/* Print the picture */
static void print_picture(void) {
    int i, j;

    for (i = 1; i <= 12; i++) {
        for (j = 1; j <= 12; j++) {
            print_char(p[i][j]);
        }
        bc_print_ln();
    }
    bc_print_ln(); bc_print_ln();
}

static void run_game(void) {
    int i, q, r;

    /* Initialize the BASIC compatibility layer */
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* 10-25 - Title */
    bc_tab(32); bc_print_str_ln("HANGMAN");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    /* 40 - Initialize */
    c_idx = 1;

line_50:
    /* 50 - Reset for new word */
    for (i = 1; i <= 20; i++) {
        d[i] = '-';
    }
    m = 0;

    /* 60 - Clear used letters */
    for (i = 1; i <= 26; i++) {
        n[i][0] = '\0';
    }

    /* 70-90 - Initialize picture */
    init_picture();

    /* 95-97 - Check if all words done */
    if (c_idx >= N_WORDS) {
        bc_print_str_ln("YOU DID ALL THE WORDS!!");
        goto line_999;
    }

line_100:
    /* 100-115 - Pick random word */
    q = bc_int(N_WORDS * bc_rnd()) + 1;
    if (u[q] == 1) goto line_100;
    u[q] = 1;
    c_idx = c_idx + 1;
    t1 = 0;

    /* 150 - Get word (simulate READ) */
    strcpy(a_str, words[q - 1]);

    /* 160 - Store letters */
    l_len = strlen(a_str);
    for (i = 1; i <= l_len; i++) {
        l[i] = a_str[i - 1];
    }

line_170:
    /* 170-200 - Show used letters */
    bc_print_str_ln("HERE ARE THE LETTERS YOU USED:");
    for (i = 1; i <= 26; i++) {
        bc_print_str(n[i]);
        if (n[i + 1][0] == '\0') goto line_200;
        bc_print_str(",");
    }

line_200:
    bc_print_ln(); bc_print_ln();
    for (i = 1; i <= l_len; i++) {
        print_char(d[i]);
    }
    bc_print_ln(); bc_print_ln();

    /* 210 - Get guess */
    strcpy(g_str, bc_input_str("WHAT IS YOUR GUESS"));
    r = 0;

    /* 220-250 - Check if already guessed */
    for (i = 1; i <= 26; i++) {
        if (n[i][0] == '\0') goto line_250;
        if (strcmp(g_str, n[i]) == 0) {
            bc_print_str_ln("YOU GUESSED THAT LETTER BEFORE!");
            goto line_170;
        }
    }
    bc_print_str_ln("PROGRAM ERROR.  RUN AGAIN.");
    goto line_999;

line_250:
    strcpy(n[i], g_str);
    t1 = t1 + 1;

    /* 260-280 - Check if letter in word */
    for (i = 1; i <= l_len; i++) {
        char buf[2];
        buf[0] = l[i];
        buf[1] = '\0';
        if (strcmp(buf, g_str) == 0) {
            /* 280 - Found it! */
            d[i] = g_str[0];
            r = r + 1;
        }
    }

    /* 270/275 - No match found? */
    if (r == 0) goto line_290;
    goto line_300;

line_290:
    m = m + 1;
    goto line_400;

line_300:
    /* 300-320 - Check if word complete */
    for (i = 1; i <= l_len; i++) {
        if (d[i] == '-') goto line_320;
    }
    goto line_390;

line_320:
    bc_print_ln();
    for (i = 1; i <= l_len; i++) {
        print_char(d[i]);
    }
    bc_print_ln(); bc_print_ln();

    /* 330-350 - Guess the whole word */
    strcpy(b_str, bc_input_str("WHAT IS YOUR GUESS FOR THE WORD"));
    if (strcmp(a_str, b_str) == 0) goto line_360;
    bc_print_str_ln("WRONG.  TRY ANOTHER LETTER.");
    bc_print_ln();
    goto line_170;

line_360:
    /* 360-370 - Correct! */
    bc_print_str("RIGHT!!  IT TOOK YOU");
    bc_print_num_semi(t1);
    bc_print_str_ln("GUESSES!");
    goto line_370;

line_370:
    strcpy(w_str, bc_input_str("WANT ANOTHER WORD"));
    if (strcmp(w_str, "YES") == 0) goto line_50;
    bc_print_ln();
    bc_print_str_ln("IT'S BEEN FUN!  BYE FOR NOW.");
    goto line_999;

line_390:
    bc_print_str_ln("YOU FOUND THE WORD!");
    goto line_370;

line_400:
    /* 400-410 - Wrong guess */
    bc_print_ln(); bc_print_ln();
    bc_print_str_ln("SORRY, THAT LETTER ISN'T IN THE WORD.");

    /* 410 - ON M GOTO for body part message */
    switch (m) {
        case 1: bc_print_str_ln("FIRST, WE DRAW A HEAD"); break;
        case 2: bc_print_str_ln("NOW WE DRAW A BODY."); break;
        case 3: bc_print_str_ln("NEXT WE DRAW AN ARM."); break;
        case 4: bc_print_str_ln("THIS TIME IT'S THE OTHER ARM."); break;
        case 5: bc_print_str_ln("NOW, LET'S DRAW THE RIGHT LEG."); break;
        case 6: bc_print_str_ln("THIS TIME WE DRAW THE LEFT LEG."); break;
        case 7: bc_print_str_ln("NOW WE PUT UP A HAND."); break;
        case 8: bc_print_str_ln("NEXT THE OTHER HAND."); break;
        case 9: bc_print_str_ln("NOW WE DRAW ONE FOOT"); break;
        case 10: bc_print_str_ln("HERE'S THE OTHER FOOT -- YOU'RE HUNG!!"); break;
    }

    /* 470 - ON M GOTO for drawing */
    switch (m) {
        case 1:
            /* 480 - Head */
            p[3][6] = '-'; p[3][7] = '-'; p[3][8] = '-';
            p[4][5] = '('; p[4][6] = '.'; p[4][8] = '.'; p[4][9] = ')';
            p[5][6] = '-'; p[5][7] = '-'; p[5][8] = '-';
            break;
        case 2:
            /* 490 - Body */
            for (i = 6; i <= 9; i++) p[i][7] = 'X';
            break;
        case 3:
            /* 500 - Right arm */
            for (i = 4; i <= 7; i++) p[i][i - 1] = '\\';
            break;
        case 4:
            /* 510 - Left arm */
            p[4][11] = '/'; p[5][10] = '/'; p[6][9] = '/'; p[7][8] = '/';
            break;
        case 5:
            /* 520 - Right leg */
            p[10][6] = '/'; p[11][5] = '/';
            break;
        case 6:
            /* 530 - Left leg */
            p[10][8] = '\\'; p[11][9] = '\\';
            break;
        case 7:
            /* 540 - Right hand */
            p[3][11] = '\\';
            break;
        case 8:
            /* 550 - Left hand */
            p[3][3] = '/';
            break;
        case 9:
            /* 560 - Right foot */
            p[12][10] = '\\'; p[12][11] = '-';
            break;
        case 10:
            /* 570 - Left foot */
            p[12][3] = '-'; p[12][4] = '/';
            break;
    }

    /* 580-590 - Print picture */
    print_picture();

    if (m != 10) goto line_170;

    /* 600-610 - Lost */
    bc_print_str("SORRY, YOU LOSE.  THE WORD WAS ");
    bc_print_str_ln(a_str);
    bc_print_str("YOU MISSED THAT ONE.  DO YOU ");
    goto line_370;

line_999:
    bc_print_str_ln("BYE NOW");

    basic_compat_cleanup();
}

/*
 * RND test mode - outputs N random numbers for comparison testing.
 * Run with: ./hangman --rnd-test <count>
 */
static void rnd_test_mode(int count) {
    basic_compat_init(72);

    for (int i = 0; i < count; i++) {
        bc_print_num_ln(bc_rnd());
    }

    basic_compat_cleanup();
}

int main(int argc, char *argv[]) {
    /* Check for test modes */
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
