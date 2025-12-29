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

static void run_game(void) {
    int A, D, R, H, A1, D1;
    double T, C;
    char c_str[256];

    if (!basic_compat_init(72)) {
        fprintf(stderr, "Failed to initialize BASIC compatibility layer\n");
        return;
    }

    /* Lines 2-6: Title */
    bc_tab(33); bc_print_str_ln("ORBIT");
    bc_tab(15); bc_print_str_ln("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");
    bc_print_ln();
    bc_print_ln();
    bc_print_ln();

    /* Lines 10-230: Instructions */
    bc_print_str_ln("SOMEWHERE ABOVE YOUR PLANET IS A ROMULAN SHIP.");
    bc_print_ln();
    bc_print_str_ln("THE SHIP IS IN A CONSTANT POLAR ORBIT.  ITS");
    bc_print_str_ln("DISTANCE FROM THE CENTER OF YOUR PLANET IS FROM");
    bc_print_str_ln("10,000 TO 30,000 MILES AND AT ITS PRESENT VELOCITY CAN");
    bc_print_str_ln("CIRCLE YOUR PLANET ONCE EVERY 12 TO 36 HOURS.");
    bc_print_ln();
    bc_print_str_ln("UNFORTUNATELY, THEY ARE USING A CLOAKING DEVICE SO");
    bc_print_str_ln("YOU ARE UNABLE TO SEE THEM, BUT WITH A SPECIAL");
    bc_print_str_ln("INSTRUMENT YOU CAN TELL HOW NEAR THEIR SHIP YOUR");
    bc_print_str_ln("PHOTON BOMB EXPLODED.  YOU HAVE SEVEN HOURS UNTIL THEY");
    bc_print_str_ln("HAVE BUILT UP SUFFICIENT POWER IN ORDER TO ESCAPE");
    bc_print_str_ln("YOUR PLANET'S GRAVITY.");
    bc_print_ln();
    bc_print_str_ln("YOUR PLANET HAS ENOUGH POWER TO FIRE ONE BOMB AN HOUR.");
    bc_print_ln();
    bc_print_str_ln("AT THE BEGINNING OF EACH HOUR YOU WILL BE ASKED TO GIVE AN");
    bc_print_str_ln("ANGLE (BETWEEN 0 AND 360) AND A DISTANCE IN UNITS OF");
    bc_print_str_ln("100 MILES (BETWEEN 100 AND 300), AFTER WHICH YOUR BOMB'S");
    bc_print_str_ln("DISTANCE FROM THE ENEMY SHIP WILL BE GIVEN.");
    bc_print_ln();
    bc_print_str_ln("AN EXPLOSION WITHIN 5,000 MILES OF THE ROMULAN SHIP");
    bc_print_str_ln("WILL DESTROY IT.");
    bc_print_ln();
    bc_print_str_ln("BELOW IS A DIAGRAM TO HELP YOU VISUALIZE YOUR PLIGHT.");
    bc_print_ln();
    bc_print_ln();
    bc_print_str_ln("                          90");
    bc_print_str_ln("                    0000000000000");
    bc_print_str_ln("                 0000000000000000000");
    bc_print_str_ln("               000000           000000");
    bc_print_str_ln("             00000                 00000");
    bc_print_str_ln("            00000    XXXXXXXXXXX    00000");
    bc_print_str_ln("           00000    XXXXXXXXXXXXX    00000");
    bc_print_str_ln("          0000     XXXXXXXXXXXXXXX     0000");
    bc_print_str_ln("         0000     XXXXXXXXXXXXXXXXX     0000");
    bc_print_str_ln("        0000     XXXXXXXXXXXXXXXXXXX     0000");
    bc_print_str_ln("180<== 00000     XXXXXXXXXXXXXXXXXXX     00000 ==>0");
    bc_print_str_ln("        0000     XXXXXXXXXXXXXXXXXXX     0000");
    bc_print_str_ln("         0000     XXXXXXXXXXXXXXXXX     0000");
    bc_print_str_ln("          0000     XXXXXXXXXXXXXXX     0000");
    bc_print_str_ln("           00000    XXXXXXXXXXXXX    00000");
    bc_print_str_ln("            00000    XXXXXXXXXXX    00000");
    bc_print_str_ln("             00000                 00000");
    bc_print_str_ln("               000000           000000");
    bc_print_str_ln("                 0000000000000000000");
    bc_print_str_ln("                    0000000000000");
    bc_print_str_ln("                         270");
    bc_print_ln();
    bc_print_str_ln("X - YOUR PLANET");
    bc_print_str_ln("O - THE ORBIT OF THE ROMULAN SHIP");
    bc_print_ln();
    bc_print_str_ln("ON THE ABOVE DIAGRAM, THE ROMULAN SHIP IS CIRCLING");
    bc_print_str_ln("COUNTERCLOCKWISE AROUND YOUR PLANET.  DON'T FORGET THAT");
    bc_print_str_ln("WITHOUT SUFFICIENT POWER THE ROMULAN SHIP'S ALTITUDE");
    bc_print_str_ln("AND ORBITAL RATE WILL REMAIN CONSTANT.");
    bc_print_ln();
    bc_print_str_ln("GOOD LUCK.  THE FEDERATION IS COUNTING ON YOU.");

line_270:
    A = bc_int(360 * bc_rnd());
    D = bc_int(200 * bc_rnd() + 200);
    R = bc_int(20 * bc_rnd() + 10);
    H = 0;

line_310:
    if (H == 7) goto line_490;
    H = H + 1;
    bc_print_ln();
    bc_print_ln();
    bc_print_str("THIS IS HOUR");
    bc_print_num_semi(H);
    bc_print_str_ln(", AT WHAT ANGLE DO YOU WISH TO SEND");
    bc_print_str("YOUR PHOTON BOMB");
    A1 = (int)bc_input_num_default();
    bc_print_str("HOW FAR OUT DO YOU WISH TO DETONATE IT");
    D1 = (int)bc_input_num_default();
    bc_print_ln();
    bc_print_ln();

    A = A + R;
    if (A < 360) goto line_400;
    A = A - 360;

line_400:
    T = bc_abs(A - A1);
    if (T < 180) goto line_430;
    T = 360 - T;

line_430:
    C = bc_sqr(D * D + D1 * D1 - 2 * D * D1 * bc_cos(T * 3.14159 / 180));
    bc_print_str("YOUR PHOTON BOMB EXPLODED");
    bc_print_num_semi(C);
    bc_print_str_ln("*10^2 MILES FROM THE");
    bc_print_str_ln("ROMULAN SHIP.");

    if (C <= 50) goto line_470;
    goto line_310;

line_470:
    bc_print_str_ln("YOU HAVE SUCCESFULLY COMPLETED YOUR MISSION.");
    goto line_500;

line_490:
    bc_print_str_ln("YOU HAVE ALLOWED THE ROMULANS TO ESCAPE.");

line_500:
    bc_print_str_ln("ANOTHER ROMULAN SHIP HAS GONE INTO ORBIT.");
    bc_print_str("DO YOU WISH TO TRY TO DESTROY IT");
    strcpy(c_str, bc_input_str_default());
    if (strcmp(c_str, "YES") == 0) goto line_270;
    bc_print_str_ln("GOOD BYE.");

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
