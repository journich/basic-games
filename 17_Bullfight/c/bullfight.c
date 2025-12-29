/*
 * Bullfight - C Port
 * From "BASIC Computer Games" by David Ahl
 *
 * C port using the Altair-C-Basic compatibility layer for
 * 100% output compatibility with the original BASIC version.
 *
 * A bullfighting simulation where you must survive passes with
 * the bull and try to kill it for glory.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basic_compat.h"

/* Global variables */
static double d[6];         /* D(1) through D(5) - stats */
static const char *l_str[6]; /* L$(1) through L$(5) - quality descriptions */
static int a;               /* Bull quality (1-5) */
static double c_val;        /* Picadores/Toreadores skill */
static int z;               /* Kill flag */
static int z1;              /* Yes/no input result */
static double l_score;      /* Bravery score */
static char a_str[256];     /* Picadores/Toreadores name part */
static char b_str[256];     /* Picadores/Toreadores name suffix */

/* FNA(K) = INT(RND(1)*2+1) - returns 1 or 2 */
static int fna(void) {
    return bc_int(bc_rnd() * 2 + 1);
}

/* GOSUB 1930 - get YES/NO input */
static void get_yes_no(void) {
    char input[256];
line_1930:
    strcpy(input, bc_input_str_default());
    if (strcmp(input, "YES") == 0) {
        z1 = 1;
        return;
    }
    if (strcmp(input, "NO") == 0) {
        z1 = 2;
        return;
    }
    bc_print_str_ln("INCORRECT ANSWER - - PLEASE TYPE 'YES' OR 'NO'.");
    goto line_1930;
}

/* GOSUB 1610 - rate picadores/toreadores */
static void rate_crew(void) {
    double b_val, t_val;
    int dead;

    b_val = 3.0 / a * bc_rnd();

    if (b_val < 0.37) {
        c_val = 0.5;
    } else if (b_val < 0.5) {
        c_val = 0.4;
    } else if (b_val < 0.63) {
        c_val = 0.3;
    } else if (b_val < 0.87) {
        c_val = 0.2;
    } else {
        c_val = 0.1;
    }

    t_val = bc_int(10 * c_val + 0.2);
    bc_print_str("THE ");
    bc_print_str(a_str);
    bc_print_str(b_str);
    bc_print_str(" DID A ");
    bc_print_str(l_str[(int)t_val]);
    bc_print_str_ln(" JOB.");

    if (t_val < 4) {
        bc_print_ln();
        return;
    }

    if (t_val == 5) {
        /* Awful job */
        if (strcmp(a_str, "TOREAD") != 0) {
            bc_print_num(fna());
            bc_print_str("OF THE HORSES OF THE ");
            bc_print_str(a_str);
            bc_print_str(b_str);
            bc_print_str_ln(" KILLED.");
        }
        bc_print_num(fna());
        bc_print_str("OF THE ");
        bc_print_str(a_str);
        bc_print_str(b_str);
        bc_print_str_ln(" KILLED.");
        bc_print_ln();
        return;
    }

    /* Poor job (t_val == 4) */
    dead = fna();
    if (dead == 1) {
        if (strcmp(a_str, "TOREAD") != 0) {
            bc_print_str("ONE OF THE HORSES OF THE ");
            bc_print_str(a_str);
            bc_print_str(b_str);
            bc_print_str_ln(" WAS KILLED.");
        }
        dead = fna();
        if (dead == 1) {
            bc_print_str("ONE OF THE ");
            bc_print_str(a_str);
            bc_print_str(b_str);
            bc_print_str_ln(" WAS KILLED.");
        } else {
            bc_print_str("NO ");
            bc_print_str(a_str);
            bc_print_str(b_str);
            bc_print_str_ln(" WERE KILLED.");
        }
    } else {
        bc_print_str("NO ");
        bc_print_str(a_str);
        bc_print_str(b_str);
        bc_print_str_ln(" WERE KILLED.");
    }
    bc_print_ln();
}

static void run_game(void) {
    int i, e, h_val;
    double m, f, k, u, fnc_val, fnd_val;
    char z_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Line 10-30: Title */
    bc_tab(34); bc_print_str_ln("BULL");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");

    /* Line 200: Three blank lines */
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    /* Initialize */
    l_score = 1;
    d[5] = 1;
    d[4] = 1;

    /* DATA statements - quality descriptions */
    l_str[1] = "SUPERB";
    l_str[2] = "GOOD";
    l_str[3] = "FAIR";
    l_str[4] = "POOR";
    l_str[5] = "AWFUL";

    /* Line 205-207: Instructions */
    bc_print_str("DO YOU WANT INSTRUCTIONS");
    strcpy(z_str, bc_input_str_default());
    if (strcmp(z_str, "NO") == 0) goto line_400;

    /* Line 210-390: Instructions */
    bc_print_str_ln("HELLO, ALL YOU BLOODLOVERS AND AFICIONADOS.");
    bc_print_str_ln("HERE IS YOUR BIG CHANCE TO KILL A BULL.");
    bc_print_ln();
    bc_print_str_ln("ON EACH PASS OF THE BULL, YOU MAY TRY");
    bc_print_str_ln("0 - VERONICA (DANGEROUS INSIDE MOVE OF THE CAPE)");
    bc_print_str_ln("1 - LESS DANGEROUS OUTSIDE MOVE OF THE CAPE");
    bc_print_str_ln("2 - ORDINARY SWIRL OF THE CAPE.");
    bc_print_ln();
    bc_print_str_ln("INSTEAD OF THE ABOVE, YOU MAY TRY TO KILL THE BULL");
    bc_print_str_ln("ON ANY TURN: 4 (OVER THE HORNS), 5 (IN THE CHEST).");
    bc_print_str_ln("BUT IF I WERE YOU,");
    bc_print_str_ln("I WOULDN'T TRY IT BEFORE THE SEVENTH PASS.");
    bc_print_ln();
    bc_print_str_ln("THE CROWD WILL DETERMINE WHAT AWARD YOU DESERVE");
    bc_print_str_ln("(POSTHUMOUSLY IF NECESSARY).");
    bc_print_str_ln("THE BRAVER YOU ARE, THE BETTER THE AWARD YOU RECEIVE.");
    bc_print_ln();
    bc_print_str_ln("THE BETTER THE JOB THE PICADORES AND TOREADORES DO,");
    bc_print_str_ln("THE BETTER YOUR CHANCES ARE.");

line_400:
    bc_print_ln();
    bc_print_ln();

    /* Line 420-430: Initialize d array */
    d[5] = 1;
    d[4] = 1;
    d[3] = 0;

    /* Line 455: Draw a bull */
    a = bc_int(bc_rnd() * 5 + 1);

    /* Line 490: Print bull quality */
    bc_print_str("YOU HAVE DRAWN A ");
    bc_print_str(l_str[a]);
    bc_print_str_ln(" BULL.");

    if (a > 4) {
        bc_print_str_ln("YOU'RE LUCKY.");
    } else if (a < 2) {
        bc_print_str_ln("GOOD LUCK.  YOU'LL NEED IT.");
        bc_print_ln();
    }

    bc_print_ln();

    /* Line 590-610: Rate picadores */
    strcpy(a_str, "PICADO");
    strcpy(b_str, "RES");
    rate_crew();
    d[1] = c_val;

    /* Line 630-650: Rate toreadores */
    strcpy(a_str, "TOREAD");
    strcpy(b_str, "ORES");
    rate_crew();
    d[2] = c_val;

    bc_print_ln();
    bc_print_ln();

    /* Main game loop */
    z = 0;

line_680:
    if (z == 1) goto line_1310;

    /* Line 690-700: Increment pass counter */
    d[3] = d[3] + 1;
    bc_print_str("PASS NUMBER");
    bc_print_num_ln(d[3]);

    if (d[3] < 3) goto line_760;

    /* Line 720-735: Offer kill attempt */
    bc_print_str("HERE COMES THE BULL.  TRY FOR A KILL");
    get_yes_no();
    if (z1 == 1) goto line_1130;
    bc_print_str("CAPE MOVE");
    goto line_800;

line_760:
    bc_print_str_ln("THE BULL IS CHARGING AT YOU!  YOU ARE THE MATADOR--");
    bc_print_str("DO YOU WANT TO KILL THE BULL");
    get_yes_no();
    if (z1 == 1) goto line_1130;
    bc_print_str("WHAT MOVE DO YOU MAKE WITH THE CAPE");

line_800:
    e = (int)bc_input_num_default();

    if (e != bc_int(bc_abs(e))) goto line_830;
    if (e < 3) goto line_850;

line_830:
    bc_print_str_ln("DON'T PANIC, YOU IDIOT!  PUT DOWN A CORRECT NUMBER");
    goto line_800;

line_850:
    /* Calculate move difficulty */
    if (e == 0) {
        m = 3;
    } else if (e == 1) {
        m = 2;
    } else {
        m = 0.5;
    }

    l_score = l_score + m;

    /* Line 940: Calculate gore chance */
    f = (6 - a + m / 10) * bc_rnd() / ((d[1] + d[2] + d[3] / 10) * 5);

    if (f < 0.51) goto line_680;

    bc_print_str_ln("THE BULL HAS GORED YOU!");

line_970:
    if (fna() == 1) {
        /* Dead */
        bc_print_str_ln("YOU ARE DEAD.");
        d[4] = 1.5;
        goto line_1310;
    }

    /* Still alive */
    bc_print_str_ln("YOU ARE STILL ALIVE.");
    bc_print_ln();
    bc_print_str("DO YOU RUN FROM THE RING");
    get_yes_no();

    if (z1 == 2) goto line_1070;

    bc_print_str_ln("COWARD");
    d[4] = 0;
    goto line_1310;

line_1070:
    bc_print_str_ln("YOU ARE BRAVE.  STUPID, BUT BRAVE.");
    if (fna() == 1) {
        d[4] = 2;
        goto line_680;
    }
    bc_print_str_ln("YOU ARE GORED AGAIN!");
    goto line_970;

line_1130:
    /* Kill attempt */
    z = 1;
    bc_print_ln();
    bc_print_str_ln("IT IS THE MOMENT OF TRUTH.");
    bc_print_ln();
    bc_print_str("HOW DO YOU TRY TO KILL THE BULL");
    h_val = (int)bc_input_num_default();

    if (h_val == 4 || h_val == 5) goto line_1230;

    bc_print_str_ln("YOU PANICKED.  THE BULL GORED YOU.");
    goto line_970;

line_1230:
    /* Calculate kill success */
    k = (6 - a) * 10 * bc_rnd() / ((d[1] + d[2]) * 5 * d[3]);

    if (h_val == 4) {
        /* Over the horns - easier */
        if (k > 0.8) goto line_960_gore;
    } else {
        /* In the chest - harder */
        if (k > 0.2) goto line_960_gore;
    }

    bc_print_str_ln("YOU KILLED THE BULL!");
    d[5] = 2;
    goto line_1320;

line_960_gore:
    bc_print_str_ln("THE BULL HAS GORED YOU!");
    goto line_970;

line_1310:
    bc_print_ln();

line_1320:
    bc_print_ln();
    bc_print_ln();

    /* Award section */
    if (d[4] != 0) goto line_1390;

    bc_print_str_ln("THE CROWD BOOS FOR TEN MINUTES.  IF YOU EVER DARE TO SHOW");
    bc_print_str_ln("YOUR FACE IN A RING AGAIN, THEY SWEAR THEY WILL KILL YOU--");
    bc_print_str_ln("UNLESS THE BULL DOES FIRST.");
    goto line_1580;

line_1390:
    /* Calculate FND and FNC for awards */
    /* FND(Q) = (4.5+L/6-(D(1)+D(2))*2.5+4*D(4)+2*D(5)-D(3)^2/120-A) */
    fnd_val = 4.5 + l_score / 6 - (d[1] + d[2]) * 2.5 + 4 * d[4] + 2 * d[5] - (d[3] * d[3]) / 120 - a;

    if (d[4] == 2) {
        bc_print_str_ln("THE CROWD CHEERS WILDLY!");
        goto line_1450;
    }

    if (d[5] == 2) {
        bc_print_str_ln("THE CROWD CHEERS!");
        bc_print_ln();
    }

line_1450:
    bc_print_str_ln("THE CROWD AWARDS YOU");

    /* FNC(Q) = FND(Q) * RND(1) */
    fnc_val = fnd_val * bc_rnd();
    if (fnc_val < 2.4) goto line_1570;

    fnc_val = fnd_val * bc_rnd();
    if (fnc_val < 4.9) goto line_1550;

    fnc_val = fnd_val * bc_rnd();
    if (fnc_val < 7.4) goto line_1520;

    bc_print_str_ln("OLE!  YOU ARE 'MUY HOMBRE'!! OLE!  OLE!");
    goto line_1580;

line_1520:
    bc_print_str_ln("BOTH EARS OF THE BULL!");
    bc_print_str_ln("OLE!");
    goto line_1580;

line_1550:
    bc_print_str_ln("ONE EAR OF THE BULL.");
    goto line_1580;

line_1570:
    bc_print_str_ln("NOTHING AT ALL.");

line_1580:
    bc_print_ln();
    bc_print_str_ln("ADIOS");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    basic_compat_cleanup();
}

/*
 * RND test mode - outputs N random numbers for comparison testing.
 * Run with: ./bullfight --rnd-test <count>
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
