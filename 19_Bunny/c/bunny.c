/*
 * Bunny - C Port
 * From "BASIC Computer Games" by David Ahl
 *
 * C port using the Altair-C-Basic compatibility layer for
 * 100% output compatibility with the original BASIC version.
 *
 * Displays an ASCII art bunny using a clever encoding scheme
 * where DATA statements define the drawing positions.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basic_compat.h"

/* DATA values for the bunny pattern */
static const char *data_values[] = {
    /* B(0) through B(4) - line 290 */
    "2", "21", "14", "14", "25",
    /* Bunny data - lines 300-430 */
    "1", "2", "-1", "0", "2", "45", "50", "-1", "0", "5", "43", "52", "-1", "0", "7", "41", "52", "-1",
    "1", "9", "37", "50", "-1", "2", "11", "36", "50", "-1", "3", "13", "34", "49", "-1", "4", "14", "32", "48", "-1",
    "5", "15", "31", "47", "-1", "6", "16", "30", "45", "-1", "7", "17", "29", "44", "-1", "8", "19", "28", "43", "-1",
    "9", "20", "27", "41", "-1", "10", "21", "26", "40", "-1", "11", "22", "25", "38", "-1", "12", "22", "24", "36", "-1",
    "13", "34", "-1", "14", "33", "-1", "15", "31", "-1", "17", "29", "-1", "18", "27", "-1",
    "19", "26", "-1", "16", "28", "-1", "13", "30", "-1", "11", "31", "-1", "10", "32", "-1",
    "8", "33", "-1", "7", "34", "-1", "6", "13", "16", "34", "-1", "5", "12", "16", "35", "-1",
    "4", "12", "16", "35", "-1", "3", "12", "15", "35", "-1", "2", "35", "-1", "1", "35", "-1",
    "2", "34", "-1", "3", "34", "-1", "4", "33", "-1", "6", "33", "-1", "10", "32", "34", "34", "-1",
    "14", "17", "19", "25", "28", "31", "35", "35", "-1", "15", "19", "23", "30", "36", "36", "-1",
    "14", "18", "21", "21", "24", "30", "37", "37", "-1", "13", "18", "23", "29", "33", "38", "-1",
    "12", "29", "31", "33", "-1", "11", "13", "17", "17", "19", "19", "22", "22", "24", "31", "-1",
    "10", "11", "17", "18", "22", "22", "24", "24", "29", "29", "-1",
    "22", "23", "26", "29", "-1", "27", "29", "-1", "28", "29", "-1", "4096",
    NULL
};

/* Print 6 newlines (form feed substitute) */
static void print_newlines(void) {
    int i;
    for (i = 1; i <= 6; i++) {
        bc_print_str(bc_chr(10));
    }
}

static void run_game(void) {
    int b[5];       /* B(0) through B(4) */
    int i, j, x, y;
    int l_val;      /* ASCII letter code */
    int data_idx;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 10-30: Title */
    bc_tab(33); bc_print_str_ln("BUNNY");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    /* Initialize DATA pointer */
    bc_data_init(data_values, sizeof(data_values) / sizeof(data_values[0]) - 1);

    /* Line 120: Read B(I) for I=0 to 4 */
    for (i = 0; i <= 4; i++) {
        b[i] = (int)bc_read_num();
    }

    /* Line 130: GOSUB 260 - print 6 newlines */
    print_newlines();

    /* Line 140: L=64 - ASCII letter code */
    l_val = 64;

    /* Main drawing loop */
line_160:
    bc_print_ln();

line_170:
    x = (int)bc_read_num();

    /* Line 170: IF X<0 THEN 160 */
    if (x < 0) goto line_160;

    /* Line 175: IF X>128 THEN 240 */
    if (x > 128) goto line_240;

    /* Line 180: TAB to position X, read Y */
    bc_tab(x);
    y = (int)bc_read_num();

    /* Line 190-210: Print characters from X to Y */
    for (i = x; i <= y; i++) {
        j = i - 5 * bc_int(i / 5.0);
        bc_print_str(bc_chr(l_val + b[j]));
    }

    /* Line 220: Go back for more on this line */
    goto line_170;

line_240:
    /* Line 240: GOSUB 260 then GOTO 450 (end) */
    print_newlines();

    basic_compat_cleanup();
}

/*
 * RND test mode - outputs N random numbers for comparison testing.
 * Run with: ./bunny --rnd-test <count>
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
