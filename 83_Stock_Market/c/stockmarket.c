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

/* Stock values and portfolio */
static double S[6];   /* Stock prices (1-5) */
static double P[6];   /* Portfolio holdings (1-5) */
static double Z[6];   /* Transactions (1-5) */
static double C_arr[6]; /* Change in stock value (1-5) */

/* Game state variables */
static double A;      /* Market trend slope */
static double T5;     /* Total value of transactions */
static int X9;        /* New cycle flag */
static int N1, N2;    /* Large change day counts */
static double E1, E2; /* Large change flags */
static int T8;        /* Days for trend slope */
static int I1, I2;    /* Stocks with large changes */

/* Forward declaration of subroutine */
static void gosub_830(void);

/* Helper function for comma print with string */
static void bc_print_str_comma(const char *str) {
    bc_print_str(str);
    /* Advance to next print zone (14 characters) */
    int col = bc_pos();
    int next_zone = ((col / 14) + 1) * 14;
    while (bc_pos() < next_zone) {
        bc_print_str(" ");
    }
}

static void run_game(void) {
    int X = 1;
    double Z9;        /* Instructions flag */
    double C;         /* Total cash assets */
    double T;         /* Total stock assets */
    double D;         /* Total assets */
    double Z4, Z5, Z6; /* NYSE average values */
    double P5, S5;    /* Day's purchases and sales */
    double B5;        /* Brokerage fee */
    double C5;        /* Cash assets temp */
    double Q9;        /* Continue flag */
    int I, J;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 10-30: Title */
    bc_tab(30); bc_print_str_ln("STOCK MARKET");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 113-120: Initialize variables */
    X = 1;
    A = bc_int((bc_rnd() / 10) * 100 + 0.5) / 100.0;
    T5 = 0;
    X9 = 0;
    N1 = 0;
    N2 = 0;
    E1 = 0;
    E2 = 0;

    /* Lines 122-126: Instructions prompt */
    bc_print_str("DO YOU WANT THE INSTRUCTIONS (YES-TYPE 1, NO-TYPE 0)");
    Z9 = bc_input_num_default();
    bc_print_ln();
    bc_print_ln();
    if (Z9 < 1) goto line_200;

    /* Lines 130-147: Instructions */
    bc_print_str_ln("THIS PROGRAM PLAYS THE STOCK MARKET.  YOU WILL BE GIVEN");
    bc_print_str_ln("$10,000 AND MAY BUY OR SELL STOCKS.  THE STOCK PRICES WILL");
    bc_print_str_ln("BE GENERATED RANDOMLY AND THEREFORE THIS MODEL DOES NOT");
    bc_print_str_ln("REPRESENT EXACTLY WHAT HAPPENS ON THE EXCHANGE.  A TABLE");
    bc_print_str_ln("OF AVAILABLE STOCKS, THEIR PRICES, AND THE NUMBER OF SHARES");
    bc_print_str_ln("IN YOUR PORTFOLIO WILL BE PRINTED.  FOLLOWING THIS, THE");
    bc_print_str_ln("INITIALS OF EACH STOCK WILL BE PRINTED WITH A QUESTION");
    bc_print_str_ln("MARK.  HERE YOU INDICATE A TRANSACTION.  TO BUY A STOCK");
    bc_print_str_ln("TYPE +NNN, TO SELL A STOCK TYPE -NNN, WHERE NNN IS THE");
    bc_print_str_ln("NUMBER OF SHARES.  A BROKERAGE FEE OF 1% WILL BE CHARGED");
    bc_print_str_ln("ON ALL TRANSACTIONS.  NOTE THAT IF A STOCK'S VALUE DROPS");
    bc_print_str_ln("TO ZERO IT MAY REBOUND TO A POSITIVE VALUE AGAIN.  YOU");
    bc_print_str_ln("HAVE $10,000 TO INVEST.  USE INTEGERS FOR ALL YOUR INPUTS.");
    bc_print_str_ln("(NOTE:  TO GET A 'FEEL' FOR THE MARKET RUN FOR AT LEAST");
    bc_print_str_ln("10 DAYS)");
    bc_print_str_ln("-----GOOD LUCK!-----");

line_200:
    /* Lines 220-260: Initial stock values */
    S[1] = 100;
    S[2] = 85;
    S[3] = 150;
    S[4] = 140;
    S[5] = 110;

    /* Lines 266-269: Initial trend duration and sign */
    T8 = bc_int(4.99 * bc_rnd() + 1);
    if (bc_rnd() > 0.5) goto line_270;
    A = -A;

line_270:
    /* Line 280: Randomize initial values */
    gosub_830();

    /* Lines 290-310: Initialize portfolio */
    for (I = 1; I <= 5; I++) {
        P[I] = 0;
        Z[I] = 0;
    }

    /* Lines 320-335: Initialize cash assets */
    bc_print_ln();
    bc_print_ln();
    C = 10000;

    /* Lines 340-358: Print initial portfolio */
    bc_print_str("STOCK");
    bc_print_str_comma("");
    bc_print_str(" ");
    bc_print_str_comma("");
    bc_print_str("INITIALS");
    bc_print_str_comma("");
    bc_print_str_ln("PRICE/SHARE");
    bc_print_str("INT. BALLISTIC MISSILES");
    bc_print_str_comma("");
    bc_print_str("  IBM");
    bc_print_str_comma("");
    bc_print_num_ln(S[1]);
    bc_print_str("RED CROSS OF AMERICA");
    bc_print_str_comma("");
    bc_print_str("  RCA");
    bc_print_str_comma("");
    bc_print_num_ln(S[2]);
    bc_print_str("LICHTENSTEIN, BUMRAP & JOKE");
    bc_print_str_comma("");
    bc_print_str("  LBJ");
    bc_print_str_comma("");
    bc_print_num_ln(S[3]);
    bc_print_str("AMERICAN BANKRUPT CO.");
    bc_print_str_comma("");
    bc_print_str("  ABC");
    bc_print_str_comma("");
    bc_print_num_ln(S[4]);
    bc_print_str("CENSURED BOOKS STORE");
    bc_print_str_comma("");
    bc_print_str("  CBS");
    bc_print_str_comma("");
    bc_print_num_ln(S[5]);

line_360:
    /* Lines 360-394: Calculate totals */
    bc_print_ln();
    Z4 = Z5;
    Z5 = 0;
    T = 0;
    for (I = 1; I <= 5; I++) {
        Z5 = Z5 + S[I];
        T = T + S[I] * P[I];
    }
    Z5 = bc_int(100 * (Z5 / 5) + 0.5) / 100.0;
    Z6 = bc_int((Z5 - Z4) * 100 + 0.5) / 100.0;
    D = T + C;

    /* Lines 395-399: Print NYSE average */
    if (X9 > 0) goto line_398;
    bc_print_str("NEW YORK STOCK EXCHANGE AVERAGE: ");
    bc_print_num_ln(Z5);
    goto line_399;

line_398:
    bc_print_str("NEW YORK STOCK EXCHANGE AVERAGE: ");
    bc_print_num_semi(Z5);
    bc_print_str("NET CHANGE");
    bc_print_num_ln(Z6);

line_399:
    bc_print_ln();

    /* Lines 400-410: Print assets */
    T = bc_int(100 * T + 0.5) / 100.0;
    bc_print_str("TOTAL STOCK ASSETS ARE   $");
    bc_print_num_ln(T);
    C = bc_int(100 * C + 0.5) / 100.0;
    bc_print_str("TOTAL CASH ASSETS ARE    $");
    bc_print_num_ln(C);
    D = bc_int(100 * D + 0.5) / 100.0;
    bc_print_str("TOTAL ASSETS ARE         $");
    bc_print_num_ln(D);
    bc_print_ln();

    /* Lines 411-414: Continue prompt */
    if (X9 == 0) goto line_416;
    bc_print_str("DO YOU WISH TO CONTINUE (YES-TYPE 1, NO-TYPE 0)");
    Q9 = bc_input_num_default();
    if (Q9 < 1) goto line_998;

line_416:
    /* Lines 420-525: Input transactions */
    bc_print_str_ln("WHAT IS YOUR TRANSACTION IN");

line_420:
    bc_print_str("IBM");
    Z[1] = bc_input_num_default();
    bc_print_str("RCA");
    Z[2] = bc_input_num_default();
    bc_print_str("LBJ");
    Z[3] = bc_input_num_default();
    bc_print_str("ABC");
    Z[4] = bc_input_num_default();
    bc_print_str("CBS");
    Z[5] = bc_input_num_default();
    bc_print_ln();

    /* Lines 530-656: Process transactions */
    P5 = 0;
    S5 = 0;
    for (I = 1; I <= 5; I++) {
        Z[I] = bc_int(Z[I] + 0.5);
        if (Z[I] <= 0) goto line_610;
        P5 = P5 + Z[I] * S[I];
        goto line_620;
line_610:
        S5 = S5 - Z[I] * S[I];
        if (-Z[I] <= P[I]) goto line_620;
        bc_print_str_ln("YOU HAVE OVERSOLD A STOCK; TRY AGAIN.");
        goto line_420;
line_620:
        ;
    }

    /* Line 625: Total value of transactions */
    T5 = P5 + S5;

    /* Line 640: Brokerage fee */
    B5 = bc_int(0.01 * T5 * 100 + 0.5) / 100.0;

    /* Lines 654-660: Check if affordable */
    C5 = C - P5 - B5 + S5;
    if (C5 >= 0) goto line_674;
    bc_print_str("YOU HAVE USED $");
    bc_print_num_semi(-C5);
    bc_print_str_ln(" MORE THAN YOU HAVE.");
    goto line_420;

line_674:
    C = C5;

    /* Lines 680-700: Update portfolio */
    for (I = 1; I <= 5; I++) {
        P[I] = P[I] + Z[I];
    }

    /* Line 720: Calculate new stock values */
    gosub_830();

    /* Lines 755-774: End of day report */
    bc_print_ln();
    bc_print_str_ln("**********     END OF DAY'S TRADING     **********");
    bc_print_ln();
    bc_print_ln();
    if (X9 < 1) goto line_769;

line_769:
    bc_print_str("STOCK");
    bc_print_str_comma("");
    bc_print_str("PRICE/SHARE");
    bc_print_str_comma("");
    bc_print_str("HOLDINGS");
    bc_print_str_comma("");
    bc_print_str("VALUE");
    bc_print_str_comma("");
    bc_print_str_ln("NET PRICE CHANGE");
    bc_print_str("IBM");
    bc_print_str_comma("");
    bc_print_num_comma(S[1]);
    bc_print_num_comma(P[1]);
    bc_print_num_comma(S[1] * P[1]);
    bc_print_num_ln(C_arr[1]);
    bc_print_str("RCA");
    bc_print_str_comma("");
    bc_print_num_comma(S[2]);
    bc_print_num_comma(P[2]);
    bc_print_num_comma(S[2] * P[2]);
    bc_print_num_ln(C_arr[2]);
    bc_print_str("LBJ");
    bc_print_str_comma("");
    bc_print_num_comma(S[3]);
    bc_print_num_comma(P[3]);
    bc_print_num_comma(S[3] * P[3]);
    bc_print_num_ln(C_arr[3]);
    bc_print_str("ABC");
    bc_print_str_comma("");
    bc_print_num_comma(S[4]);
    bc_print_num_comma(P[4]);
    bc_print_num_comma(S[4] * P[4]);
    bc_print_num_ln(C_arr[4]);
    bc_print_str("CBS");
    bc_print_str_comma("");
    bc_print_num_comma(S[5]);
    bc_print_num_comma(P[5]);
    bc_print_num_comma(S[5] * P[5]);
    bc_print_num_ln(C_arr[5]);
    X9 = 1;
    bc_print_ln();
    bc_print_ln();
    goto line_360;

line_998:
    bc_print_str_ln("HOPE YOU HAD FUN!!");

    basic_compat_cleanup();
}

/* Subroutine at lines 830-997: Calculate new stock values */
static void gosub_830(void) {
    int I;
    double X1, W3;

    /* Lines 840-847: N1 countdown - pick new I1 if needed */
    if (N1 > 0) goto line_850;
    I1 = bc_int(4.99 * bc_rnd() + 1);
    N1 = bc_int(4.99 * bc_rnd() + 1);
    E1 = 1;

line_850:
    /* Lines 851-857: N2 countdown - pick new I2 if needed */
    if (N2 > 0) goto line_860;
    I2 = bc_int(4.99 * bc_rnd() + 1);
    N2 = bc_int(4.99 * bc_rnd() + 1);
    E2 = 1;

line_860:
    /* Lines 861-862: Decrement counters */
    N1 = N1 - 1;
    N2 = N2 - 1;

    /* Lines 900-970: Update each stock */
    for (I = 1; I <= 5; I++) {
        X1 = bc_rnd();
        if (X1 > 0.25) goto line_920;
        X1 = 0.25;
        goto line_935;

line_920:
        if (X1 > 0.5) goto line_925;
        X1 = 0.5;
        goto line_935;

line_925:
        if (X1 > 0.75) goto line_930;
        X1 = 0.75;
        goto line_935;

line_930:
        X1 = 0.0;

line_935:
        W3 = 0;
        if (E1 < 1) goto line_945;
        if (bc_int(I1 + 0.5) != bc_int(I + 0.5)) goto line_945;
        W3 = 10;
        E1 = 0;

line_945:
        if (E2 < 1) goto line_955;
        if (bc_int(I2 + 0.5) != bc_int(I + 0.5)) goto line_955;
        W3 = W3 - 10;
        E2 = 0;

line_955:
        C_arr[I] = bc_int(A * S[I]) + X1 + bc_int(3 - 6 * bc_rnd() + 0.5) + W3;
        C_arr[I] = bc_int(100 * C_arr[I] + 0.5) / 100.0;
        S[I] = S[I] + C_arr[I];
        if (S[I] > 0) goto line_967;
        C_arr[I] = 0;
        S[I] = 0;
        goto line_970;

line_967:
        S[I] = bc_int(100 * S[I] + 0.5) / 100.0;

line_970:
        ;
    }

    /* Lines 972-997: Change trend after T8 days */
    T8 = T8 - 1;
    if (T8 < 1) goto line_985;
    return;

line_985:
    T8 = bc_int(4.99 * bc_rnd() + 1);
    A = bc_int((bc_rnd() / 10) * 100 + 0.5) / 100.0;
    {
        double S4 = bc_rnd();
        if (S4 <= 0.5) return;
        A = -A;
    }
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
