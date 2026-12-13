#include "menu_loop.h"

#include "game_state.h"
#include "components/cursor.h"
#include "graphics/backgrounds.h"
#include "graphics/display.h"
#include "tick.h"
#include "graphics/objects.h"

#include <tonc_bios.h>
#include "debug.h"

void temp_load_menu_objects() {
    // TODO make cursor pal the "B&W" pal
    if (NIGHT_NUM > 0) {
        Objects.set_and_load_tiles(OBJECT_MENU_NIGHT_MARKER, NIGHT_NUM - 1);
        Objects.show(OBJECT_MENU_NIGHT_MARKER);
        Objects.set_position(OBJECT_MENU_NIGHT_MARKER,79,98);
    }

    if (GAME_PROGRESS >= BEAT_NIGHT_5) {
        Objects.set_and_load(OBJECT_MENU_SIXTH_NIGHT);
        Objects.show(OBJECT_MENU_SIXTH_NIGHT);
        Objects.set_position(OBJECT_MENU_SIXTH_NIGHT,32,111);

        if (GAME_PROGRESS >= BEAT_NIGHT_6) {
            Objects.set_and_load(OBJECT_MENU_CUSTOM_NIGHT);
            Objects.show(OBJECT_MENU_CUSTOM_NIGHT);
            Objects.set_position(OBJECT_MENU_CUSTOM_NIGHT,32,125);
        }
    }
}

void init_menu() {
    Cursor.load();
    Cursor.set_choice(MENU_CHOICE_NEW_GAME);
    Backgrounds.set_and_load_all(BACKGROUND_MENU_FREDDY);
    Backgrounds.set_and_load_all(BACKGROUND_MENU_MAIN_TEXT);
    Display.set_main_menu();
    temp_load_menu_objects();
    init_clock();
}

void run_top_menu() {
    init_menu();


    while (GAME_PHASE == MENU_HOME) {
        tick_main_menu();
        VBlankIntrWait();
    }

    Cursor.hide(); // TODO create "hide all objects" function
    Objects.hide(OBJECT_MENU_CUSTOM_NIGHT); // TODO create "hide all objects" function
    Objects.hide(OBJECT_MENU_SIXTH_NIGHT); // TODO create "hide all objects" function
    Objects.hide(OBJECT_MENU_NIGHT_MARKER); // TODO create "hide all objects" function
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
            case MENU_CUSTOM_NIGHT:
                // TODO custom night menu
                break;
            default: // exit function when any other state is reached
                return;
        }
    }
}
