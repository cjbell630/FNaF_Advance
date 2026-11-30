#include "menu_loop.h"

#include <tonc_bios.h>

#include "menu.h"

#include "debug.h"
#include "game_state.h"
#include "components/cursor.h"

void run_top_menu() {
    init_menu();
    mgba_printf("initialized menu\n");

    while (GAME_PHASE == MENU_HOME) {
        tick_main_menu();
        // TODO: random flickering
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