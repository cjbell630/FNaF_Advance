#include "menu_loop.h"

#include <string.h>
#include <tonc_bios.h>
#include <tonc_memdef.h>
#include <tonc_memmap.h>
#include <tonc_oam.h>

#include "debug.h"
#include "game_state.h"
#include "components/cursor.h"
#include "graphics/background.h"
#include "graphics/display.h"
#include "tick.h"
#include "graphics/objects.h"
#include "images/sprites/menu/menu_sixth_night.h"
#include "images/sprites/menu/menu_custom_night.h"
#include "images/sprites/menu/menu_night_marker.h"

void temp_load_menu_objects() {
    // TODO make cursor pal the "B&W" pal
    if (NIGHT_NUM > 0) {
        // TODO make enum
        obj_set_attr(
            &oam_mem[OBJECT_MENU_NIGHT_MARKER],
            ATTR0_REG | ATTR0_WIDE | ATTR0_4BPP,
            ATTR1_SIZE_16x8,
            ATTR2_PALBANK(0) | ATTR2_ID(2) | ATTR2_PRIO(3)
        );
        int tiles_start = 32 * (NIGHT_NUM - 1);
        memcpy(&tile_mem[4][2], &menu_night_markerTiles[tiles_start], menu_night_markerTilesLen / 7);
        Objects.show(OBJECT_MENU_NIGHT_MARKER);
        Objects.set_position(OBJECT_MENU_NIGHT_MARKER,79,98);
    }

    if (GAME_PROGRESS >= BEAT_NIGHT_5) {
        obj_set_attr(
            &oam_mem[OBJECT_MENU_SIXTH_NIGHT],
            ATTR0_REG | ATTR0_WIDE | ATTR0_4BPP,
            ATTR1_SIZE_64x32,
            ATTR2_PALBANK(0) | ATTR2_ID(4) | ATTR2_PRIO(3)
        );
        memcpy(&tile_mem[4][4], &menu_sixth_nightTiles, menu_sixth_nightTilesLen);
        Objects.show(OBJECT_MENU_SIXTH_NIGHT);
        Objects.set_position(OBJECT_MENU_SIXTH_NIGHT,32,111);

        if (GAME_PROGRESS >= BEAT_NIGHT_6) {
            obj_set_attr(
                &oam_mem[OBJECT_MENU_CUSTOM_NIGHT],
                ATTR0_REG | ATTR0_WIDE | ATTR0_4BPP,
                ATTR1_SIZE_64x32,
                ATTR2_PALBANK(0) | ATTR2_ID(36) | ATTR2_PRIO(3)
            );
            memcpy(&tile_mem[4][36], &menu_custom_nightTiles, menu_custom_nightTilesLen);

            Objects.show(OBJECT_MENU_CUSTOM_NIGHT);
            Objects.set_position(OBJECT_MENU_CUSTOM_NIGHT,32,125);
        }
    }
}

void init_menu() {
    Cursor.load();
    Cursor.set_choice(MENU_CHOICE_NEW_GAME);
    Background.set_main_menu(); // TODO move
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
