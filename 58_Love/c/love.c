/*
 * Love - C Port
 * From "BASIC Computer Games" by David Ahl
 *
 * A tribute to Robert Indiana's "LOVE" artwork.
 * Displays the word LOVE using a user-provided message as the fill pattern.
 *
 * C port using the Altair-C-Basic compatibility layer for
 * 100% output compatibility with the original BASIC version.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basic_compat.h"

/* DATA values from the BASIC program - defines the LOVE shape */
static int data[] = {
    60,1,12,26,9,12,3,8,24,17,8,4,6,23,21,6,4,6,22,12,5,6,5,
    4,6,21,11,8,6,4,4,6,21,10,10,5,4,4,6,21,9,11,5,4,
    4,6,21,8,11,6,4,4,6,21,7,11,7,4,4,6,21,6,11,8,4,
    4,6,19,1,1,5,11,9,4,4,6,19,1,1,5,10,10,4,4,6,18,2,1,6,8,11,4,
    4,6,17,3,1,7,5,13,4,4,6,15,5,2,23,5,1,29,5,17,8,
    1,29,9,9,12,1,13,5,40,1,1,13,5,40,1,4,6,13,3,10,6,12,5,1,
    5,6,11,3,11,6,14,3,1,5,6,11,3,11,6,15,2,1,
    6,6,9,3,12,6,16,1,1,6,6,9,3,12,6,7,1,10,
    7,6,7,3,13,6,6,2,10,7,6,7,3,13,14,10,8,6,5,3,14,6,6,2,10,
    8,6,5,3,14,6,7,1,10,9,6,3,3,15,6,16,1,1,
    9,6,3,3,15,6,15,2,1,10,6,1,3,16,6,14,3,1,10,10,16,6,12,5,1,
    11,8,13,27,1,11,8,13,27,1,60
};
static int data_ptr = 0;
static int data_count = sizeof(data) / sizeof(data[0]);

static int read_data(void) {
    if (data_ptr < data_count) {
        return data[data_ptr++];
    }
    return 0;
}

static void restore_data(void) {
    data_ptr = 0;
}

static void run_game(void) {
    char a_str[256];        /* A$ - user's message */
    int l;                  /* L - length of message */
    char t_str[121];        /* T$(120) - repeated message pattern, 1-indexed */
    int i, j;
    int c;                  /* Line counter */
    int a1, p;              /* Position and print/space flag */
    int a_val;              /* Current DATA value */

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 2-6: Title */
    bc_tab(33); bc_print_str_ln("LOVE");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Line 20-50: Instructions */
    bc_print_str_ln("A TRIBUTE TO THE GREAT AMERICAN ARTIST, ROBERT INDIANA.");
    bc_print_str_ln("HIS GREATEST WORK WILL BE REPRODUCED WITH A MESSAGE OF");
    bc_print_str_ln("YOUR CHOICE UP TO 60 CHARACTERS.  IF YOU CAN'T THINK OF");
    bc_print_str_ln("A MESSAGE, SIMPLE TYPE THE WORD 'LOVE'");
    bc_print_ln();

    /* Line 60: Get message */
    strcpy(a_str, bc_input_str("YOUR MESSAGE, PLEASE"));
    l = bc_len(a_str);

    /* Line 70: Print 10 blank lines */
    for (i = 1; i <= 10; i++) {
        bc_print_ln();
    }

    /* Line 100-130: Fill T$ with repeated message (1-indexed, up to 120 chars) */
    /* T$(J*L+I) = MID$(A$,I,1) for J=0 to INT(60/L), I=1 to L */
    memset(t_str, ' ', 120);
    t_str[120] = '\0';

    for (j = 0; j <= bc_int(60.0 / (double)l); j++) {
        for (i = 1; i <= l; i++) {
            int idx = j * l + i;
            if (idx >= 1 && idx <= 120) {
                const char *ch = bc_mid(a_str, i, 1);
                t_str[idx - 1] = ch[0];  /* Convert to 0-based for C array */
            }
        }
    }

    /* Line 140: Initialize line counter */
    c = 0;

    restore_data();

line_200:
    /* Line 200: Initialize for new line */
    a1 = 1;
    p = 1;     /* 1 = print message chars, 0 = print spaces */
    c = c + 1;
    if (c == 37) {
        goto line_999;
    }

    /* Line 205: New line */
    bc_print_ln();

line_210:
    /* Line 210: Read next DATA value */
    a_val = read_data();
    a1 = a1 + a_val;

    if (p == 1) {
        goto line_300;
    }

    /* Line 240: Print spaces */
    for (i = 1; i <= a_val; i++) {
        bc_print_str(" ");
    }
    p = 1;
    goto line_400;

line_300:
    /* Line 300: Print message characters */
    for (i = a1 - a_val; i <= a1 - 1; i++) {
        if (i >= 1 && i <= 120) {
            char ch[2];
            ch[0] = t_str[i - 1];  /* Convert to 0-based */
            ch[1] = '\0';
            bc_print_str(ch);
        }
    }
    p = 0;

line_400:
    /* Line 400: Check if line complete */
    if (a1 > 60) {
        goto line_200;
    }

    /* Line 410: Continue reading data for this line */
    goto line_210;

line_999:
    /* Line 999: Print 10 blank lines and end */
    for (i = 1; i <= 10; i++) {
        bc_print_ln();
    }

    basic_compat_cleanup();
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
