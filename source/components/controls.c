#include "tonc_input.h"
#include "controls.h"

#include "cursor.h"
#include "equipment.h"
#include "camera/cam_minimap.h"
#include "debug.h"
#include "graphics/graphics.h"
#include "animatronics/animatronics_controller.h"
#include "ctrl/game_state.h"

// TODO move this to graphics
const u8 SPEED_SCALE = 3;
const u16 ART_WIDTH = 354;
const u16 GBA_SCREEN_WIDTH = 240;
const u16 RIGHT_CAP = ART_WIDTH - GBA_SCREEN_WIDTH; // 114
const u8 BUTTONS_WIDTH = 16;
const u8 L_BUTTONS_CAP = BUTTONS_WIDTH + 1;
const u16 R_BUTTONS_CAP = RIGHT_CAP - BUTTONS_WIDTH - 1;
s16 office_horiz_scroll = 57/*RIGHT_CAP/2*/, y = 0; // TODO reset on night start

/* CONTROL MACROS */

/* Office */
#define CTRL_OFFICE_SCROLL key_tri_shoulder() // L scrolls left, R scrolls right
#define CTRL_DOOR key_hit(KEY_A)
#define CTRL_LIGHT key_hit(KEY_B)
#define can_press_left_buttons office_horiz_scroll < L_BUTTONS_CAP
#define can_press_right_buttons office_horiz_scroll > R_BUTTONS_CAP
#define CTRL_HONK key_hit(KEY_A) && key_hit(KEY_B)

/* Cams */
#define CTRL_OPEN_CAM key_hit(KEY_SELECT | KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT) //D-Pad or Select
#define CTRL_CLOSE_CAM key_hit(KEY_SELECT | KEY_B | KEY_A) // Face buttons or Select

/* MENU */
#define CTRL_MENU_UP key_hit(KEY_UP)
#define CTRL_MENU_DOWN key_hit(KEY_DOWN | KEY_SELECT)
#define CTRL_MENU_START key_hit(KEY_START | KEY_A) // Choose option

/* END CONTROL MACROS */

/**
 * Called for every control scheme
 */
void controls_universal() {
    key_poll();
}

void controls_menu() {
    controls_universal();

    // TODO make menu a component or something along those lines and
    // move some logic back to menu.c

    // Selection Keys
    if (CTRL_MENU_DOWN) {
        Cursor.down();
    }
    if (CTRL_MENU_UP) {
        Cursor.up();
    }

    // Start keys
    if (CTRL_MENU_START) {
        switch (Cursor.get_choice()) {
            case MENU_NEW_GAME:
                GAME_PHASE = NIGHT_NEWSPAPER;
                NIGHT_NUM = 1;
                break;
            case MENU_CONTINUE:
                GAME_PHASE = NIGHT_INTRO;
                // NIGHT_NUM = 5; // preset to saved night
                break;
            case MENU_NIGHT_SIX:
                GAME_PHASE = NIGHT_INTRO;
                NIGHT_NUM = 6;
                break;
            case MENU_CUSTOM_NIGHT:
                // TODO implement custom night menu
                break;
            default:
                break;
        }
        //return;
    }
}

void scroll_cams_controls(const int shoulder_input) {
    if (shoulder_input != 0) {
        s16 new_scroll = office_horiz_scroll + (SPEED_SCALE * shoulder_input);
        new_scroll = (new_scroll > RIGHT_CAP)
                         ? RIGHT_CAP
                         : // if too far right, fix
                         (new_scroll < 0)
                         ? 0
                         : // if too far left, fix
                         new_scroll; // otherwise, don't change
        if (office_horiz_scroll != new_scroll) {
            office_horiz_scroll = new_scroll;
            Graphics.set_office_scroll(office_horiz_scroll);
        }
    }
    //y += key_tri_vert();

    //REG_BG0VOFS = y;
}


void controls_office() {
    controls_universal();
    if (CTRL_OPEN_CAM) {
        Equipment.toggle(CAMERA);
        return;
    }
    scroll_cams_controls(CTRL_OFFICE_SCROLL);
    if (can_press_left_buttons) {
        if (CTRL_LIGHT) {
            Equipment.toggle(LEFT_LIGHT);
        }
        if (CTRL_DOOR) {
            Equipment.toggle(LEFT_DOOR);
        }
    } else if (can_press_right_buttons) {
        if (CTRL_LIGHT) {
            Equipment.toggle(RIGHT_LIGHT);
        }
        if (CTRL_DOOR) {
            Equipment.toggle(RIGHT_DOOR);
        }
    } else if (CTRL_HONK) {
        // TODO
        mgba_printf("nose honked :)\n");
    }
}


/**
 * TODO
 */
void controls_office_power_off() {
    controls_universal();
    scroll_cams_controls(CTRL_OFFICE_SCROLL);
    if (!(can_press_left_buttons || can_press_right_buttons) && CTRL_HONK) {
        // TODO
        mgba_printf("nose honked :)\n");
    }
}

void controls_cam() {
    controls_universal();
    if (CTRL_CLOSE_CAM) {
        // TODO this doesn't really need to be toggle tho, esp since there are no side effects of disabling camera
        // TODO all of this should automatically be called whenever the cams are brought down
        Equipment.toggle(CAMERA);
        Graphics.game_display_office();
        Animatronics.on_cams_down();
        return;
    }
    CamMinimap.move_focus(
        key_hit(KEY_RIGHT) ? 1 : key_hit(KEY_LEFT) ? -1 : 0,
        key_hit(KEY_UP) ? 1 : key_hit(KEY_DOWN) ? -1 : 0
    );
}

struct ControlsWrapper Controls = {
    .update_office = &controls_office,
    .update_cam = &controls_cam,
    .update_menu = &controls_menu,
    .update_office_power_off = &controls_office_power_off
};
