#include "ctrl/menu.h"
#include "util/random.h"
#include "game_state.h"
#include "components/controls.h"
#include "graphics/background.h"
#include "components/cursor.h"
#include "graphics/display.h"

#include <string.h>
#include <tonc_bios.h>
#include <tonc_input.h>
#include <tonc_memmap.h>
#include "debug.h"

/* CONSTANTS */
const int MAX_FRAMES_FOR_FACE_GLITCH = 10;
const int MIN_FRAMES_FOR_FACE_GLITCH = 2;

/* END CONSTANTS */

/* Menu */

int timer;

void init_menu() {

    // TODO remove
    //memcpy(&pal_bg_mem[16], officePal, officePalLen);
    Cursor.load();
    Cursor.set_choice(MENU_NEW_GAME);

    //switch backgrounds etc
    //int stage = 0;
    //int menu_choice = 0;
    timer = -1; // TODO move timer logic to clock?

    // set up BG0 for a 4bpp 64x32t map, using
    //   using charblock 0 and screenblock 31
    Background.set_main_menu(); // TODO move
    Display.set_main_menu();
}

void tick_main_menu() {
    // TODO change alpha
    if (timer % 4 == 0) { // TODO magic numbers
        switch (rnd_max(100)) {
            case 1:
                REG_BG0HOFS = 240;
                REG_BG0VOFS = 160;
                break;
            case 2:
                REG_BG0HOFS = 0;
                REG_BG0VOFS = 160;
                break;
            case 3:
                REG_BG0HOFS = 240;
                REG_BG0VOFS = 0;
                break;
            default:
                REG_BG0HOFS = 0;
                REG_BG0VOFS = 0;
                break;
        }
    }
    Controls.update_menu();
    timer++;
}
