/*
 * Hexapawn - C Port
 * Original BASIC from "BASIC Computer Games" by David Ahl
 *
 * Based on Martin Gardner's "The Unexpected Hanging and Other
 * Mathematical Diversions", Chapter Eight: A Matchbox Game-Learning Machine
 *
 * C port using the Altair-C-Basic compatibility layer for
 * 100% output compatibility with the original BASIC version.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "basic_compat.h"

/* Board configurations (19 positions x 9 squares) */
static int b[20][10];

/* Available moves for each position (19 positions x 4 moves) */
static int mv[20][5];

/* Current board state S(9) - 1=player O, -1=computer X, 0=empty */
static int s[10];

/* Temporary board for reflection T(9) */
static int t[10];

/* Game statistics */
static int w;  /* Computer wins */
static int l;  /* Player wins (computer losses) */

/* Current position and move indices */
static int x;  /* Current board position index */
static int y;  /* Current move index */
static int r_flag;  /* Reflection flag */

/* P$ = "X.O" - piece characters */
static const char *piece_str = "X.O";

/* DEF FNR(X) - Reflect position (mirror horizontally) */
static int fnr(int x) {
    /* -3*(X=1)-(X=3)-4*(X=6)-6*(X=4)-7*(X=9)-9*(X=7)+FNS(X) */
    int result = 0;
    if (x == 1) result -= 3;
    if (x == 3) result -= 1;
    if (x == 6) result -= 4;
    if (x == 4) result -= 6;
    if (x == 9) result -= 7;
    if (x == 7) result -= 9;
    /* FNS: -X*(X=2 OR X=5 OR X=8) */
    if (x == 2 || x == 5 || x == 8) result -= x;
    return result;
}

/* DEF FNM(Y) - Get destination from move (units digit) */
static int fnm(int y) {
    return y - (y / 10) * 10;
}

/* GOSUB 1000 - Print the board */
static void print_board(void) {
    int i, j;
    bc_print_ln();
    for (i = 1; i <= 3; i++) {
        bc_tab(10);
        for (j = 1; j <= 3; j++) {
            /* MID$(P$, S((I-1)*3+J)+2, 1) */
            int piece = s[(i - 1) * 3 + j];
            char ch = piece_str[piece + 1];  /* -1->0, 0->1, 1->2 */
            char buf[2];
            buf[0] = ch;
            buf[1] = '\0';
            bc_print_str(buf);
        }
        bc_print_ln();
    }
    bc_print_ln();
}

/* Initialize board and move data from DATA statements */
static void init_data(void) {
    /* Board configurations - 19 boards x 9 squares */
    static const int board_data[19][9] = {
        {-1,-1,-1, 1, 0, 0, 0, 1, 1},
        {-1,-1,-1, 0, 1, 0, 1, 0, 1},
        {-1, 0,-1,-1, 1, 0, 0, 0, 1},
        { 0,-1,-1, 1,-1, 0, 0, 0, 1},
        {-1, 0,-1, 1, 1, 0, 0, 1, 0},
        {-1,-1, 0, 1, 0, 1, 0, 0, 1},
        { 0,-1,-1, 0,-1, 1, 1, 0, 0},
        { 0,-1,-1,-1, 1, 1, 1, 0, 0},
        {-1, 0,-1,-1, 0, 1, 0, 1, 0},
        { 0,-1,-1, 0, 1, 0, 0, 0, 1},
        { 0,-1,-1, 0, 1, 0, 1, 0, 0},
        {-1, 0, 0, 1, 1, 1, 0, 0, 0},
        { 0, 0,-1,-1,-1, 1, 0, 0, 0},
        { 0,-1, 0,-1, 1, 1, 0, 0, 0},
        {-1, 0, 0,-1, 1, 0, 0, 0, 0},
        { 0,-1, 0, 1,-1, 0, 0, 0, 0},
        { 0, 0,-1,-1, 1, 0, 0, 0, 0},
        { 0,-1, 0, 0,-1, 1, 0, 0, 0},
        {-1, 0, 0,-1, 1, 0, 0, 0, 0}
    };

    /* Move data - 19 positions x 4 moves (0 = no move) */
    static const int move_data[19][4] = {
        {24, 25, 36,  0},
        {14, 15, 36,  0},
        {15, 35, 36, 47},
        {36, 58, 59,  0},
        {15, 35, 36,  0},
        {24, 25, 26,  0},
        {26, 57, 58,  0},
        {26, 35,  0,  0},
        {47, 48,  0,  0},
        {35, 36,  0,  0},
        {35, 36,  0,  0},
        {36,  0,  0,  0},
        {47, 58,  0,  0},
        {15,  0,  0,  0},
        {26, 47,  0,  0},
        {47, 58,  0,  0},
        {35, 36, 47,  0},
        {28, 58,  0,  0},
        {15, 47,  0,  0}
    };

    int i, j;

    for (i = 1; i <= 19; i++) {
        for (j = 1; j <= 9; j++) {
            b[i][j] = board_data[i - 1][j - 1];
        }
    }

    for (i = 1; i <= 19; i++) {
        for (j = 1; j <= 4; j++) {
            mv[i][j] = move_data[i - 1][j - 1];
        }
    }
}

/* Print instructions */
static void print_instructions(void) {
    bc_print_ln();
    bc_print_str_ln("THIS PROGRAM PLAYS THE GAME OF HEXAPAWN.");
    bc_print_str_ln("HEXAPAWN IS PLAYED WITH CHESS PAWNS ON A 3 BY 3 BOARD.");
    bc_print_str_ln("THE PAWNS ARE MOVED AS IN CHESS - ONE SPACE FORWARD TO");
    bc_print_str_ln("AN EMPTY SPACE OR ONE SPACE FORWARD AND DIAGONALLY TO");
    bc_print_str_ln("CAPTURE AN OPPOSING MAN.  ON THE BOARD, YOUR PAWNS");
    bc_print_str_ln("ARE 'O', THE COMPUTER'S PAWNS ARE 'X', AND EMPTY ");
    bc_print_str_ln("SQUARES ARE '.'.  TO ENTER A MOVE, TYPE THE NUMBER OF");
    bc_print_str_ln("THE SQUARE YOU ARE MOVING FROM, FOLLOWED BY THE NUMBER");
    bc_print_str_ln("OF THE SQUARE YOU WILL MOVE TO.  THE NUMBERS MUST BE");
    bc_print_str_ln("SEPERATED BY A COMMA.");
    bc_print_ln();
    bc_print_str_ln("THE COMPUTER STARTS A SERIES OF GAMES KNOWING ONLY WHEN");
    bc_print_str_ln("THE GAME IS WON (A DRAW IS IMPOSSIBLE) AND HOW TO MOVE.");
    bc_print_str_ln("IT HAS NO STRATEGY AT FIRST AND JUST MOVES RANDOMLY.");
    bc_print_str_ln("HOWEVER, IT LEARNS FROM EACH GAME.  THUS, WINNING BECOMES");
    bc_print_str_ln("MORE AND MORE DIFFICULT.  ALSO, TO HELP OFFSET YOUR");
    bc_print_str_ln("INITIAL ADVANTAGE, YOU WILL NOT BE TOLD HOW TO WIN THE");
    bc_print_str_ln("GAME BUT MUST LEARN THIS BY PLAYING.");
    bc_print_ln();
    bc_print_str_ln("THE NUMBERING OF THE BOARD IS AS FOLLOWS:");
    bc_tab(10); bc_print_str_ln("123");
    bc_tab(10); bc_print_str_ln("456");
    bc_tab(10); bc_print_str_ln("789");
    bc_print_ln();
    bc_print_str_ln("FOR EXAMPLE, TO MOVE YOUR RIGHTMOST PAWN FORWARD,");
    bc_print_str_ln("YOU WOULD TYPE 9,6 IN RESPONSE TO THE QUESTION");
    bc_print_str_ln("'YOUR MOVE ?'.  SINCE I'M A GOOD SPORT, YOU'LL ALWAYS");
    bc_print_str_ln("GO FIRST.");
    bc_print_ln();
}

static void run_game(void) {
    int i, j, k;
    int m1, m2;
    char a_str[32];
    char input_buf[64];
    char *comma_ptr;

    /* Initialize the BASIC compatibility layer */
    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* 1-3 - Title */
    bc_tab(32); bc_print_str_ln("HEXAPAWN");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln(); bc_print_ln(); bc_print_ln();

    /* Initialize data */
    init_data();

    /* 15 - Initialize win/loss counters */
    w = 0;
    l = 0;

    /* 50-90 - Ask for instructions */
line_50:
    bc_print_str("INSTRUCTIONS (Y-N)");
    strcpy(a_str, bc_input_str_default());

    /* 70 - Get first character */
    if (strlen(a_str) > 0) {
        a_str[1] = '\0';
    }

    if (strcmp(a_str, "Y") == 0) {
        print_instructions();
    } else if (strcmp(a_str, "N") != 0) {
        goto line_50;
    }

line_100:
    /* 100 - Start new game */
    x = 0;
    y = 0;

    /* 111-113 - Initialize board */
    s[4] = 0; s[5] = 0; s[6] = 0;
    s[1] = -1; s[2] = -1; s[3] = -1;
    s[7] = 1; s[8] = 1; s[9] = 1;

    /* 115 - Print board */
    print_board();

line_120:
    /* 120-124 - Get player move (INPUT M1,M2) */
    bc_print_str("YOUR MOVE");
    strcpy(input_buf, bc_input_str_default());

    /* Parse comma-separated values */
    comma_ptr = strchr(input_buf, ',');
    if (comma_ptr == NULL) {
        bc_print_str_ln("ILLEGAL CO-ORDINATES.");
        goto line_120;
    }
    m1 = atoi(input_buf);
    m2 = atoi(comma_ptr + 1);

    /* 122 - Validate input */
    if (m1 < 1 || m1 > 9 || m2 < 1 || m2 > 9) {
        bc_print_str_ln("ILLEGAL CO-ORDINATES.");
        goto line_120;
    }

    /* 130 - Check if moving your own pawn */
    if (s[m1] != 1) {
        bc_print_str_ln("ILLEGAL MOVE.");
        goto line_120;
    }

    /* 150 - Can't move to your own pawn */
    if (s[m2] == 1) {
        bc_print_str_ln("ILLEGAL MOVE.");
        goto line_120;
    }

    /* 160 - Diagonal capture requires enemy piece */
    if (m2 - m1 != -3 && s[m2] != -1) {
        bc_print_str_ln("ILLEGAL MOVE.");
        goto line_120;
    }

    /* 170 - Can't move backward */
    if (m2 > m1) {
        bc_print_str_ln("ILLEGAL MOVE.");
        goto line_120;
    }

    /* 180 - Forward move must be to empty square */
    if (m2 - m1 == -3 && s[m2] != 0) {
        bc_print_str_ln("ILLEGAL MOVE.");
        goto line_120;
    }

    /* 185-186 - Move can't be more than 4 squares, no 7->3 */
    if (m2 - m1 < -4) {
        bc_print_str_ln("ILLEGAL MOVE.");
        goto line_120;
    }
    if (m1 == 7 && m2 == 3) {
        bc_print_str_ln("ILLEGAL MOVE.");
        goto line_120;
    }

    /* 190-200 - Make the move */
    s[m1] = 0;
    s[m2] = 1;

    /* 205 - Print board */
    print_board();

    /* 210 - Check if player won (reached row 1) */
    if (s[1] == 1 || s[2] == 1 || s[3] == 1) {
        goto line_820;
    }

    /* 220-223 - Check if computer has any pawns left */
    for (i = 1; i <= 9; i++) {
        if (s[i] == -1) goto line_230;
    }
    goto line_820;  /* No computer pawns - player wins */

line_230:
    /* 230-340 - Check if computer can move */
    for (i = 1; i <= 9; i++) {
        if (s[i] != -1) continue;

        /* Check if can move forward */
        if (s[i + 3] == 0) goto line_350;

        /* Check diagonal captures */
        if (fnr(i) == i) {
            /* 320 - Center column */
            if (s[i + 2] == 1 || s[i + 4] == 1) goto line_350;
        } else if (i > 3) {
            /* 300 - Middle row */
            if (s[8] == 1) goto line_350;
        } else {
            /* 280 - Top row */
            if (s[5] == 1) goto line_350;
        }
    }
    /* 340 - Computer can't move - player wins */
    goto line_820;

line_350:
    /* 350-510 - Find matching board position */
    for (i = 1; i <= 19; i++) {
        /* Create reflection */
        for (j = 1; j <= 3; j++) {
            for (k = 3; k >= 1; k--) {
                t[(j - 1) * 3 + k] = b[i][(j - 1) * 3 + 4 - k];
            }
        }

        /* Try direct match */
        r_flag = 0;
        for (j = 1; j <= 9; j++) {
            if (s[j] != b[i][j]) goto line_460;
        }
        /* Found direct match */
        goto line_540;

line_460:
        /* Try reflected match */
        for (j = 1; j <= 9; j++) {
            if (s[j] != t[j]) goto line_510;
        }
        r_flag = 1;
        goto line_540;

line_510:
        continue;
    }

    /* Should never reach here */
    bc_print_str_ln("ILLEGAL BOARD PATTERN.");
    goto line_999;

line_540:
    x = i;

    /* 550-570 - Check if computer has any valid moves left */
    for (i = 1; i <= 4; i++) {
        if (mv[x][i] != 0) goto line_600;
    }
    /* 580-590 - No moves left - resign */
    bc_print_str_ln("I RESIGN.");
    goto line_820;

line_600:
    /* 600-601 - Pick random move */
    y = bc_int(bc_rnd() * 4 + 1);
    if (mv[x][y] == 0) goto line_600;

    /* 610-633 - Execute computer's move */
    if (r_flag != 0) {
        /* Reflected move */
        bc_print_str("I MOVE FROM ");
        bc_print_str(bc_str(-fnr(mv[x][y] / 10)));
        bc_print_str(" TO ");
        bc_print_str_ln(bc_str(-fnr(fnm(mv[x][y]))));
        s[-fnr(mv[x][y] / 10)] = 0;
        s[-fnr(fnm(mv[x][y]))] = -1;
    } else {
        /* Direct move */
        bc_print_str("I MOVE FROM ");
        bc_print_str(bc_str(mv[x][y] / 10));
        bc_print_str(" TO ");
        bc_print_str_ln(bc_str(fnm(mv[x][y])));
        s[mv[x][y] / 10] = 0;
        s[fnm(mv[x][y])] = -1;
    }

    /* 640 - Print board */
    print_board();

    /* 641 - Check if computer won (reached row 3) */
    if (s[7] == -1 || s[8] == -1 || s[9] == -1) {
        goto line_870;
    }

    /* 650-670 - Check if player has any pawns left */
    for (i = 1; i <= 9; i++) {
        if (s[i] == 1) goto line_690;
    }
    goto line_870;  /* No player pawns - computer wins */

line_690:
    /* 690-790 - Check if player can move */
    for (i = 1; i <= 9; i++) {
        if (s[i] != 1) continue;

        /* Check if can move forward */
        if (s[i - 3] == 0) goto line_120;

        /* Check diagonal captures */
        if (fnr(i) == i) {
            /* 780 - Center column */
            if (s[i - 2] == -1 || s[i - 4] == -1) goto line_120;
        } else if (i < 7) {
            /* 760 - Middle row */
            if (s[2] == -1) goto line_120;
        } else {
            /* 740 - Bottom row */
            if (s[5] == -1) goto line_120;
        }
    }

    /* 800-810 - Player can't move */
    bc_print_str("YOU CAN'T MOVE, SO ");
    goto line_870;

line_820:
    /* 820-860 - Player wins */
    bc_print_str_ln("YOU WIN.");
    mv[x][y] = 0;  /* Remove losing move */
    l = l + 1;
    goto line_850;

line_850:
    bc_print_str("I HAVE WON");
    bc_print_num_semi(w);
    bc_print_str("AND YOU");
    bc_print_num_semi(l);
    bc_print_str("OUT OF");
    bc_print_num_semi(l + w);
    bc_print_str_ln("GAMES.");
    bc_print_ln();
    goto line_100;

line_870:
    /* 870-890 - Computer wins */
    bc_print_str_ln("I WIN.");
    w = w + 1;
    goto line_850;

line_999:
    basic_compat_cleanup();
}

/*
 * RND test mode - outputs N random numbers for comparison testing.
 * Run with: ./hexapawn --rnd-test <count>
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
