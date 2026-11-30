#include "menu_loop.h"

#include <tonc_bios.h>
#include <tonc_memdef.h>
#include <tonc_memmap.h>

#include "debug.h"
#include "game_state.h"
#include "components/cursor.h"
#include "graphics/background.h"
#include "graphics/display.h"
#include "tick.h"


void init_menu() {
    // TODO remove
    //memcpy(&pal_bg_mem[16], officePal, officePalLen);
    Cursor.load();
    Cursor.set_choice(MENU_NEW_GAME);

    // set up BG0 for a 4bpp 64x32t map, using
    //   using charblock 0 and screenblock 31
    Background.set_main_menu(); // TODO move
    Display.set_main_menu();
    init_clock();
    REG_BLDCNT = BLD_TOP(BLD_BG0) | BLD_BLACK; // TODO move
}

void run_top_menu() {
    init_menu();
    mgba_printf("initialized menu\n");

    while (GAME_PHASE == MENU_HOME) {
        tick_main_menu();
        VBlankIntrWait();
    }

    Cursor.hide();
}

void run_menu_loop() {
    load_progress(); // TODO should this be here or in run_top_menu?
    while (true) {
        switch (GAME_PHASE) {
            case MENU_HOME:
                run_top_menu();
                break;
            case MENU_OPTIONS:
                // TODO options menu
                break;
            default: // exit function when any other state is reached
                return;
        }
    }
}