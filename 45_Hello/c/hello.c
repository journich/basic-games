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

static void run_game(void) {
    char n_str[256], b_str[256], c_str[256], d_str[256], e_str[256], g_str[256];
    int i;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-6: Title */
    bc_tab(33); bc_print_str_ln("HELLO");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 10 */
    bc_print_str_ln("HELLO.  MY NAME IS CREATIVE COMPUTER.");

    /* Line 20 */
    bc_print_ln();
    bc_print_ln();
    bc_print_str("WHAT'S YOUR NAME");
    strcpy(n_str, bc_input_str_default());
    bc_print_ln();

    /* Line 30 */
    bc_print_str("HI THERE, ");
    bc_print_str(n_str);
    bc_print_str(", ARE YOU ENJOYING YOURSELF HERE");

line_40:
    strcpy(b_str, bc_input_str_default());
    bc_print_ln();

    /* Line 50 */
    if (strcmp(b_str, "YES") == 0) goto line_70;
    if (strcmp(b_str, "NO") == 0) goto line_80;

    /* Line 60 */
    bc_print_str(n_str);
    bc_print_str(", I DON'T UNDERSTAND YOUR ANSWER OF '");
    bc_print_str(b_str);
    bc_print_str_ln("'.");

    /* Line 65 */
    bc_print_str("PLEASE ANSWER 'YES' OR 'NO'.  DO YOU LIKE IT HERE");
    goto line_40;

line_70:
    bc_print_str("I'M GLAD TO HEAR THAT, ");
    bc_print_str(n_str);
    bc_print_str_ln(".");
    bc_print_ln();
    goto line_100;

line_80:
    bc_print_str("OH, I'M SORRY TO HEAR THAT, ");
    bc_print_str(n_str);
    bc_print_str_ln(". MAYBE WE CAN");
    bc_print_str_ln("BRIGHTEN UP YOUR VISIT A BIT.");

line_100:
    bc_print_ln();
    bc_print_str("SAY, ");
    bc_print_str(n_str);
    bc_print_str_ln(", I CAN SOLVE ALL KINDS OF PROBLEMS EXCEPT");
    bc_print_str_ln("THOSE DEALING WITH GREECE.  WHAT KIND OF PROBLEMS DO");
    bc_print_str("YOU HAVE (ANSWER SEX, HEALTH, MONEY, OR JOB)");

line_125:
    strcpy(c_str, bc_input_str_default());
    bc_print_ln();

    if (strcmp(c_str, "SEX") == 0) goto line_200;
    if (strcmp(c_str, "HEALTH") == 0) goto line_180;
    if (strcmp(c_str, "MONEY") == 0) goto line_160;
    if (strcmp(c_str, "JOB") == 0) goto line_145;

    /* Line 138 */
    bc_print_str("OH, ");
    bc_print_str(n_str);
    bc_print_str(", YOUR ANSWER OF ");
    bc_print_str(c_str);
    bc_print_str_ln(" IS GREEK TO ME.");
    goto line_250;

line_145:
    bc_print_str("I CAN SYMPATHIZE WITH YOU ");
    bc_print_str(n_str);
    bc_print_str_ln(".  I HAVE TO WORK");
    bc_print_str_ln("VERY LONG HOURS FOR NO PAY -- AND SOME OF MY BOSSES");
    bc_print_str("REALLY BEAT ON MY KEYBOARD.  MY ADVICE TO YOU, ");
    bc_print_str(n_str);
    bc_print_str_ln(",");
    bc_print_str_ln("IS TO OPEN A RETAIL COMPUTER STORE.  IT'S GREAT FUN.");
    goto line_250;

line_160:
    bc_print_str("SORRY, ");
    bc_print_str(n_str);
    bc_print_str_ln(", I'M BROKE TOO.  WHY DON'T YOU SELL");
    bc_print_str_ln("ENCYCLOPEADIAS OR MARRY SOMEONE RICH OR STOP EATING");
    bc_print_str_ln("SO YOU WON'T NEED SO MUCH MONEY?");
    goto line_250;

line_180:
    bc_print_str("MY ADVICE TO YOU ");
    bc_print_str(n_str);
    bc_print_str_ln(" IS:");
    bc_print_str_ln("     1.  TAKE TWO ASPRIN");
    bc_print_str_ln("     2.  DRINK PLENTY OF FLUIDS (ORANGE JUICE, NOT BEER!)");
    bc_print_str_ln("     3.  GO TO BED (ALONE)");
    goto line_250;

line_200:
    bc_print_str("IS YOUR PROBLEM TOO MUCH OR TOO LITTLE");
    strcpy(d_str, bc_input_str_default());
    bc_print_ln();

line_210:
    if (strcmp(d_str, "TOO MUCH") == 0) goto line_220;
    if (strcmp(d_str, "TOO LITTLE") == 0) goto line_230;

    /* Line 215 */
    bc_print_str("DON'T GET ALL SHOOK, ");
    bc_print_str(n_str);
    bc_print_str_ln(", JUST ANSWER THE QUESTION");
    bc_print_str("WITH 'TOO MUCH' OR 'TOO LITTLE'.  WHICH IS IT");
    strcpy(d_str, bc_input_str_default());
    goto line_210;

line_220:
    bc_print_str_ln("YOU CALL THAT A PROBLEM?!!  I SHOULD HAVE SUCH PROBLEMS!");
    bc_print_str("IF IT BOTHERS YOU, ");
    bc_print_str(n_str);
    bc_print_str_ln(", TAKE A COLD SHOWER.");
    goto line_250;

line_230:
    bc_print_str("WHY ARE YOU HERE IN SUFFERN, ");
    bc_print_str(n_str);
    bc_print_str_ln("?  YOU SHOULD BE");
    bc_print_str_ln("IN TOKYO OR NEW YORK OR AMSTERDAM OR SOMEPLACE WITH SOME");
    bc_print_str_ln("REAL ACTION.");

line_250:
    bc_print_ln();
    bc_print_str("ANY MORE PROBLEMS YOU WANT SOLVED, ");
    bc_print_str(n_str);

line_260:
    strcpy(e_str, bc_input_str_default());
    bc_print_ln();

    if (strcmp(e_str, "YES") == 0) goto line_280;
    if (strcmp(e_str, "NO") == 0) goto line_300;

    /* Line 275 */
    bc_print_str("JUST A SIMPLE 'YES' OR 'NO' PLEASE, ");
    bc_print_str(n_str);
    bc_print_str_ln(".");
    goto line_250;

line_280:
    bc_print_str("WHAT KIND (SEX, MONEY, HEALTH, JOB)");
    goto line_125;

line_300:
    bc_print_ln();
    bc_print_str("THAT WILL BE $5.00 FOR THE ADVICE, ");
    bc_print_str(n_str);
    bc_print_str_ln(".");
    bc_print_str_ln("PLEASE LEAVE THE MONEY ON THE TERMINAL.");

    /* Line 307: FOR I=1 TO 2000: NEXT I (busy wait - we'll skip) */
    for (i = 1; i <= 2000; i++) { }

    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

line_315:
    bc_print_str("DID YOU LEAVE THE MONEY");
    strcpy(g_str, bc_input_str_default());
    bc_print_ln();

    if (strcmp(g_str, "YES") == 0) goto line_350;
    if (strcmp(g_str, "NO") == 0) goto line_370;

    /* Line 335 */
    bc_print_str("YOUR ANSWER OF '");
    bc_print_str(g_str);
    bc_print_str("' CONFUSES ME, ");
    bc_print_str(n_str);
    bc_print_str_ln(".");
    bc_print_str_ln("PLEASE RESPOND WITH 'YES' OR 'NO'.");
    goto line_315;

line_350:
    bc_print_str("HEY, ");
    bc_print_str(n_str);
    bc_print_str_ln("??? YOU LEFT NO MONEY AT ALL!");
    bc_print_str_ln("YOU ARE CHEATING ME OUT OF MY HARD-EARNED LIVING.");
    bc_print_ln();
    bc_print_str("WHAT A RIP OFF, ");
    bc_print_str(n_str);
    bc_print_str_ln("!!!");
    bc_print_ln();
    goto line_385;

line_370:
    bc_print_str("THAT'S HONEST, ");
    bc_print_str(n_str);
    bc_print_str_ln(", BUT HOW DO YOU EXPECT");
    bc_print_str_ln("ME TO GO ON WITH MY PSYCHOLOGY STUDIES IF MY PATIENTS");
    bc_print_str_ln("DON'T PAY THEIR BILLS?");

line_385:
    bc_print_ln();
    bc_print_str("TAKE A WALK, ");
    bc_print_str(n_str);
    bc_print_str_ln(".");
    bc_print_ln();
    bc_print_ln();

    basic_compat_cleanup();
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
