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
    Cursor.load();
    Cursor.set_choice(MENU_CHOICE_NEW_GAME);
    Background.set_main_menu(); // TODO move
    Display.set_main_menu();
    init_clock();
}

void run_top_menu() {
    init_menu();

    while (GAME_PHASE == MENU_HOME) {
        tick_main_menu();
        VBlankIntrWait();
    }

    Cursor.hide(); // TODO create "hide all objects" function
}

void run_menu_loop() {
    load_progress(); // TODO should this be here or in run_top_menu?
    while (true) {
        switch (GAME_PHASE) {
            case MENU_HOME:
                run_top_menu();
                break;
            case MENU_CHOICE_OPTIONS:
                // TODO options menu
                break;
            default: // exit function when any other state is reached
                return;
        }
    }
}