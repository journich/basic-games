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
#include <math.h>
#include "basic_compat.h"

static double f[5];     /* Fur counts: f[1]=mink, f[2]=beaver, f[3]=ermine, f[4]=fox */
static double i_money;  /* Savings/money */
static double m1, b1, e1, d1;  /* Prices for mink, beaver, ermine, fox */

static const char *fur_names[5] = {"", "MINK", "BEAVER", "ERMINE", "FOX"};

/* Round to 2 decimal places like BASIC: INT((x)*10^2+.5)/10^2 */
static double round2(double x) {
    return bc_int(x * 100.0 + 0.5) / 100.0;
}

static void clear_furs(void) {
    for (int j = 1; j <= 4; j++) {
        f[j] = 0;
    }
}

static void print_introduction(void) {
    bc_print_str_ln("YOU ARE THE LEADER OF A FRENCH FUR TRADING EXPEDITION IN ");
    bc_print_str_ln("1776 LEAVING THE LAKE ONTARIO AREA TO SELL FURS AND GET");
    bc_print_str_ln("SUPPLIES FOR THE NEXT YEAR.  YOU HAVE A CHOICE OF THREE");
    bc_print_str_ln("FORTS AT WHICH YOU MAY TRADE.  THE COST OF SUPPLIES");
    bc_print_str_ln("AND THE AMOUNT YOU RECEIVE FOR YOUR FURS WILL DEPEND");
    bc_print_str_ln("ON THE FORT THAT YOU CHOOSE.");
}

static const char *ask_yes_no(const char *prompt) {
    bc_print_str_ln(prompt);
    bc_print_str("ANSWER YES OR NO");
    return bc_input_str_default();
}

static void print_sales(void) {
    bc_print_ln();
    bc_print_str("YOUR BEAVER SOLD FOR $");
    bc_print_num_semi(b1 * f[2]);
    bc_print_str("YOUR FOX SOLD FOR $");
    bc_print_num_ln(d1 * f[4]);
    bc_print_str("YOUR ERMINE SOLD FOR $");
    bc_print_num_semi(e1 * f[3]);
    bc_print_str("YOUR MINK SOLD FOR $");
    bc_print_num_ln(m1 * f[1]);
}

static void calculate_total(void) {
    i_money = m1 * f[1] + b1 * f[2] + e1 * f[3] + d1 * f[4] + i_money;
    bc_print_ln();
    bc_print_str("YOU NOW HAVE $");
    bc_print_num_semi(i_money);
    bc_print_str_ln(" INCLUDING YOUR PREVIOUS SAVINGS");
}

static void run_game(void) {
    const char *b_str;
    int fort;
    int j;
    int p;

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Title */
    bc_tab(31);
    bc_print_str_ln("FUR TRADER");
    bc_tab(15);
    bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

line_15:
    print_introduction();
    i_money = 600;

    bc_print_str_ln("DO YOU WISH TO TRADE FURS?");
    b_str = ask_yes_no("");
    if (strcmp(b_str, "YES") != 0 && strcmp(b_str, "yes") != 0 &&
        strcmp(b_str, "YES ") != 0) {
        goto line_end;
    }

    bc_print_ln();
    bc_print_str("YOU HAVE $");
    bc_print_num_semi(i_money);
    bc_print_str_ln(" SAVINGS.");
    bc_print_str_ln("AND 190 FURS TO BEGIN THE EXPEDITION.");

    /* Initialize random prices */
    e1 = round2(0.15 * bc_rnd() + 0.95);
    b1 = round2(0.25 * bc_rnd() + 1.00);

    bc_print_ln();
    bc_print_str_ln("YOUR 190 FURS ARE DISTRIBUTED AMONG THE FOLLOWING");
    bc_print_str_ln("KINDS OF PELTS: MINK, BEAVER, ERMINE AND FOX.");

    clear_furs();

    /* Get fur distribution */
    for (j = 1; j <= 4; j++) {
        bc_print_ln();
        bc_print_str("HOW MANY ");
        bc_print_str(fur_names[j]);
        bc_print_str(" PELTS DO YOU HAVE");
        f[j] = bc_input_num_default();
        f[0] = f[1] + f[2] + f[3] + f[4];
        if (f[0] == 190) goto line_1100;
        if (f[0] > 190) {
            bc_print_ln();
            bc_print_str_ln("YOU MAY NOT HAVE THAT MANY FURS.");
            bc_print_str_ln("DO NOT TRY TO CHEAT.  I CAN ADD.");
            bc_print_str_ln("YOU MUST START AGAIN.");
            goto line_15;
        }
    }

line_1100:
    bc_print_str_ln("YOU MAY TRADE YOUR FURS AT FORT 1, FORT 2,");
    bc_print_str_ln("OR FORT 3.  FORT 1 IS FORT HOCHELAGA (MONTREAL)");
    bc_print_str_ln("AND IS UNDER THE PROTECTION OF THE FRENCH ARMY.");
    bc_print_str_ln("FORT 2 IS FORT STADACONA (QUEBEC) AND IS UNDER THE");
    bc_print_str_ln("PROTECTION OF THE FRENCH ARMY.  HOWEVER, YOU MUST");
    bc_print_str_ln("MAKE A PORTAGE AND CROSS THE LACHINE RAPIDS.");
    bc_print_str_ln("FORT 3 IS FORT NEW YORK AND IS UNDER DUTCH CONTROL.");
    bc_print_str_ln("YOU MUST CROSS THROUGH IROQUOIS LAND.");

line_1110:
    bc_print_str_ln("ANSWER 1, 2, OR 3.");
    fort = (int)bc_input_num_default();

    if (fort == 1) {
        /* Fort Hochelaga (Montreal) - easiest, lowest prices */
        bc_print_str_ln("YOU HAVE CHOSEN THE EASIEST ROUTE.  HOWEVER, THE FORT");
        bc_print_str_ln("IS FAR FROM ANY SEAPORT.  THE VALUE");
        bc_print_str_ln("YOU RECEIVE FOR YOUR FURS WILL BE LOW AND THE COST");
        bc_print_str_ln("OF SUPPLIES HIGHER THAN AT FORTS STADACONA OR NEW YORK.");
        b_str = ask_yes_no("DO YOU WANT TO TRADE AT ANOTHER FORT?");
        if (strcmp(b_str, "YES") == 0 || strcmp(b_str, "yes") == 0) goto line_1110;

        i_money = i_money - 160;
        bc_print_ln();
        m1 = round2(0.2 * bc_rnd() + 0.7);
        e1 = round2(0.2 * bc_rnd() + 0.65);
        b1 = round2(0.2 * bc_rnd() + 0.75);
        d1 = round2(0.2 * bc_rnd() + 0.8);
        bc_print_str_ln("SUPPLIES AT FORT HOCHELAGA COST $150.00.");
        bc_print_str_ln("YOUR TRAVEL EXPENSES TO HOCHELAGA WERE $10.00.");
        print_sales();
        calculate_total();
        goto line_508;

    } else if (fort == 2) {
        /* Fort Stadacona (Quebec) - medium difficulty */
        bc_print_str_ln("YOU HAVE CHOSEN A HARD ROUTE.  IT IS, IN COMPARSION,");
        bc_print_str_ln("HARDER THAN THE ROUTE TO HOCHELAGA BUT EASIER THAN");
        bc_print_str_ln("THE ROUTE TO NEW YORK.  YOU WILL RECEIVE AN AVERAGE VALUE");
        bc_print_str_ln("FOR YOUR FURS AND THE COST OF YOUR SUPPLIES WILL BE AVERAGE.");
        b_str = ask_yes_no("DO YOU WANT TO TRADE AT ANOTHER FORT?");
        if (strcmp(b_str, "YES") == 0 || strcmp(b_str, "yes") == 0) goto line_1110;

        i_money = i_money - 140;
        bc_print_ln();
        m1 = round2(0.3 * bc_rnd() + 0.85);
        e1 = round2(0.15 * bc_rnd() + 0.8);
        b1 = round2(0.2 * bc_rnd() + 0.9);
        d1 = round2(0.25 * bc_rnd() + 1.0);

        p = bc_int(10.0 * bc_rnd()) + 1;
        if (p <= 2) {
            /* Lost beaver */
            f[2] = 0;
            bc_print_str_ln("YOUR BEAVER WERE TOO HEAVY TO CARRY ACROSS");
            bc_print_str_ln("THE PORTAGE.  YOU HAD TO LEAVE THE PELTS, BUT FOUND");
            bc_print_str_ln("THEM STOLEN WHEN YOU RETURNED.");
            bc_print_str_ln("SUPPLIES AT FORT STADACONA COST $125.00.");
            bc_print_str_ln("YOUR TRAVEL EXPENSES TO STADACONA WERE $15.00.");
            bc_print_str("YOUR FOX SOLD FOR $");
            bc_print_num_ln(d1 * f[4]);
            bc_print_str("YOUR ERMINE SOLD FOR $");
            bc_print_num_semi(e1 * f[3]);
            bc_print_str("YOUR MINK SOLD FOR $");
            bc_print_num_ln(m1 * f[1]);
        } else if (p <= 6) {
            bc_print_str_ln("YOU ARRIVED SAFELY AT FORT STADACONA.");
            bc_print_str_ln("SUPPLIES AT FORT STADACONA COST $125.00.");
            bc_print_str_ln("YOUR TRAVEL EXPENSES TO STADACONA WERE $15.00.");
            print_sales();
        } else if (p <= 8) {
            clear_furs();
            bc_print_str_ln("YOUR CANOE UPSET IN THE LACHINE RAPIDS.  YOU");
            bc_print_str_ln("LOST ALL YOUR FURS.");
            bc_print_str_ln("SUPPLIES AT FORT STADACONA COST $125.00.");
            bc_print_str_ln("YOUR TRAVEL EXPENSES TO STADACONA WERE $15.00.");
        } else {
            /* Lost fox */
            f[4] = 0;
            bc_print_str_ln("YOUR FOX PELTS WERE NOT CURED PROPERLY.");
            bc_print_str_ln("NO ONE WILL BUY THEM.");
            bc_print_str_ln("SUPPLIES AT FORT STADACONA COST $125.00.");
            bc_print_str_ln("YOUR TRAVEL EXPENSES TO STADACONA WERE $15.00.");
            print_sales();
        }
        calculate_total();
        goto line_508;

    } else if (fort == 3) {
        /* Fort New York - hardest, best prices */
        bc_print_str_ln("YOU HAVE CHOSEN THE MOST DIFFICULT ROUTE.  AT");
        bc_print_str_ln("FORT NEW YORK YOU WILL RECEIVE THE HIGHEST VALUE");
        bc_print_str_ln("FOR YOUR FURS.  THE COST OF YOUR SUPPLIES");
        bc_print_str_ln("WILL BE LOWER THAN AT ALL THE OTHER FORTS.");
        b_str = ask_yes_no("DO YOU WANT TO TRADE AT ANOTHER FORT?");
        if (strcmp(b_str, "YES") == 0 || strcmp(b_str, "yes") == 0) goto line_1110;

        i_money = i_money - 105;
        bc_print_ln();
        m1 = round2(0.15 * bc_rnd() + 1.05);
        e1 = round2(0.15 * bc_rnd() + 0.95);
        b1 = round2(0.25 * bc_rnd() + 1.00);
        d1 = round2(0.25 * bc_rnd() + 1.1);

        p = bc_int(10.0 * bc_rnd()) + 1;
        if (p <= 2) {
            bc_print_str_ln("YOU WERE ATTACKED BY A PARTY OF IROQUOIS.");
            bc_print_str_ln("ALL PEOPLE IN YOUR TRADING GROUP WERE");
            bc_print_str_ln("KILLED.  THIS ENDS THE GAME.");
            goto line_end;
        } else if (p <= 6) {
            bc_print_str_ln("YOU WERE LUCKY.  YOU ARRIVED SAFELY");
            bc_print_str_ln("AT FORT NEW YORK.");
            bc_print_str_ln("SUPPLIES AT NEW YORK COST $80.00.");
            bc_print_str_ln("YOUR TRAVEL EXPENSES TO NEW YORK WERE $25.00.");
            print_sales();
        } else if (p <= 8) {
            clear_furs();
            bc_print_str_ln("YOU NARROWLY ESCAPED AN IROQUOIS RAIDING PARTY.");
            bc_print_str_ln("HOWEVER, YOU HAD TO LEAVE ALL YOUR FURS BEHIND.");
            bc_print_str_ln("SUPPLIES AT NEW YORK COST $80.00.");
            bc_print_str_ln("YOUR TRAVEL EXPENSES TO NEW YORK WERE $25.00.");
        } else {
            b1 = b1 / 2;
            m1 = m1 / 2;
            bc_print_str_ln("YOUR MINK AND BEAVER WERE DAMAGED ON YOUR TRIP.");
            bc_print_str_ln("YOU RECEIVE ONLY HALF THE CURRENT PRICE FOR THESE FURS.");
            bc_print_str_ln("SUPPLIES AT NEW YORK COST $80.00.");
            bc_print_str_ln("YOUR TRAVEL EXPENSES TO NEW YORK WERE $25.00.");
            print_sales();
        }
        calculate_total();
        goto line_508;

    } else {
        goto line_1110;
    }

line_508:
    bc_print_ln();
    bc_print_str_ln("DO YOU WANT TO TRADE FURS NEXT YEAR?");
    b_str = ask_yes_no("");
    if (strcmp(b_str, "YES") == 0 || strcmp(b_str, "yes") == 0) {
        /* Reset for new year but keep money */
        bc_print_ln();
        bc_print_str("YOU HAVE $");
        bc_print_num_semi(i_money);
        bc_print_str_ln(" SAVINGS.");
        bc_print_str_ln("AND 190 FURS TO BEGIN THE EXPEDITION.");
        e1 = round2(0.15 * bc_rnd() + 0.95);
        b1 = round2(0.25 * bc_rnd() + 1.00);
        bc_print_ln();
        bc_print_str_ln("YOUR 190 FURS ARE DISTRIBUTED AMONG THE FOLLOWING");
        bc_print_str_ln("KINDS OF PELTS: MINK, BEAVER, ERMINE AND FOX.");
        clear_furs();
        for (j = 1; j <= 4; j++) {
            bc_print_ln();
            bc_print_str("HOW MANY ");
            bc_print_str(fur_names[j]);
            bc_print_str(" PELTS DO YOU HAVE");
            f[j] = bc_input_num_default();
            f[0] = f[1] + f[2] + f[3] + f[4];
            if (f[0] == 190) goto line_1100;
            if (f[0] > 190) {
                bc_print_ln();
                bc_print_str_ln("YOU MAY NOT HAVE THAT MANY FURS.");
                bc_print_str_ln("DO NOT TRY TO CHEAT.  I CAN ADD.");
                bc_print_str_ln("YOU MUST START AGAIN.");
                goto line_15;
            }
        }
        goto line_1100;
    }

line_end:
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
