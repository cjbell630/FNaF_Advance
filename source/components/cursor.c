#include "components/cursor.h"

#include "images/sprites/cursor/cursor_image.h"

#include <string.h>
#include <tonc_oam.h>
#include <tonc_types.h>

#include "debug.h"
#include "ctrl/game_state.h"
#include "graphics/objects.h"

enum MainMenuOption choice; // TODO handle for other menus

// TODO move
#define CURSOR_TILE_START 1
#define CURSOR_PALBANK 0
#define LAYER_0 3
#define LAYER_1 2
#define LAYER_2 1
#define LAYER_3 0

#define CURSOR_X 20
#define OPTION_Y(n) (85+14*(n))


enum MainMenuOption cursor_get_choice() {
    return choice;
}

void cursor_load() {
    obj_set_attr(
        &oam_mem[0],
        ATTR0_REG | ATTR0_SQUARE | ATTR0_4BPP,
        ATTR1_SIZE_8x8,
        ATTR2_PALBANK(CURSOR_PALBANK) | ATTR2_ID(CURSOR_TILE_START) | ATTR2_PRIO(LAYER_0)
    );

    Objects.show(OBJECT_CURSOR);
    memcpy(&tile_mem[4][CURSOR_TILE_START], &cursor_imageTiles, cursor_imageTilesLen);
    memcpy(&pal_obj_bank[CURSOR_PALBANK], &cursor_imagePal, cursor_imagePalLen);
    //cursor_set_choice(choice);
}

void cursor_hide() {
    Objects.hide(OBJECT_CURSOR);
}


bool cursor_set_choice(enum MainMenuOption newChoice) {
    // TODO check if option is selectable based on game progress
    // create menu state item and progress state item in game_state and use those
    // and the current choice to determine here

    switch (newChoice) {
        case MENU_CHOICE_NEW_GAME:
        case MENU_CHOICE_CONTINUE:
        case MENU_CHOICE_OPTIONS:
            break;
        case MENU_CHOICE_NIGHT_SIX:
            if (GAME_PROGRESS < BEAT_NIGHT_5) {
                return false;
            }
            break;
        case MENU_CHOICE_CUSTOM_NIGHT:
            if (GAME_PROGRESS < BEAT_NIGHT_6) {
                return false;
            }
            break;
        default:
            return false;
    }

    choice = newChoice;
    Objects.set_position(OBJECT_CURSOR, CURSOR_X, OPTION_Y(choice));
    return true;
}

void cursor_step(int step_size) {
    enum MainMenuOption new_choice = choice + step_size;
    while (
        new_choice >= MENU_CHOICE_NEW_GAME &&
        new_choice <= MENU_CHOICE_OPTIONS &&
        !cursor_set_choice(new_choice)
    ) {
        new_choice += step_size;
    }
}

void cursor_down() {
    cursor_step(1);
}

void cursor_up() {
    cursor_step(-1);
}

void cursor_select() {
    switch (Cursor.get_choice()) {
        case MENU_CHOICE_NEW_GAME:
            GAME_PHASE = NIGHT_NEWSPAPER;
            NIGHT_NUM = 1;
            break;
        case MENU_CHOICE_CONTINUE:
            GAME_PHASE = NIGHT_INTRO;
            // NIGHT_NUM = 5; // preset to saved night
            break;
        case MENU_CHOICE_NIGHT_SIX:
            GAME_PHASE = NIGHT_INTRO;
            NIGHT_NUM = 6;
            break;
        case MENU_CHOICE_CUSTOM_NIGHT:
            // TODO implement custom night menu
            break;
        default:
            break;
    }
}


struct CursorWrapper Cursor = {
    .load = &cursor_load,
    .hide = &cursor_hide,
    .down = &cursor_down,
    .up = &cursor_up,
    .set_choice = &cursor_set_choice,
    .get_choice = &cursor_get_choice,
    .select = &cursor_select
};
