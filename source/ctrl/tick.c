#include "ctrl/tick.h"
#include "util/random.h"
#include "util/util.h"
#include "components/camera/camera.h"
#include "components/animatronics/animatronics_controller.h"
#include "components/power.h"
#include "components/equipment.h"
#include "components/spooky_effects.h"
#include "ctrl/game_state.h"
#include "components/controls.h"
#include "graphics/graphics.h"
#include "debug.h"

#include "const/tonc_ext.h"

/* CONSTS */

const static int FRAMES_PER_HOUR = 5400;
const static u8 VICTORY_HOUR = 6;

/* END CONSTS */

bool cam_is_up;
enum RoomNames selected_cam;

u8 hour;

void init_clock() {
    FRAME_NUM = 1; // start at 1 so animatronics don't get a movement opportunity on the first frame
    hour = 0;
}

void update_rng() {
    if (frame_multiple(2)) {
        // every other frame
        scramble_rng(__key_curr);
    }
}

void update_in_game_clock() {
    if (frame_multiple(FRAMES_PER_HOUR)) {
        // NOTE hoping frame skips aren't a thing
        hour++;
        mgba_printf("next hour\n");
        if (hour == VICTORY_HOUR) {
            // if the night has ended
            GAME_PHASE = NIGHT_VICTORY; // trigger victory
            return;
        }
        Animatronics.on_hour(hour);
        // TODO call to update hour graphic
    }
}

void tick_power_on() {
    // Apply controls based on state of previous frame
    if (cam_is_up) {
        Controls.update_cam();
    } else if (!Equipment.is_animating_cam()) {
        Controls.update_office();
        Equipment.update();
    }

    // cam_is_up could have changed based on controller input

    cam_is_up = Equipment.is_on(CAMERA);
    selected_cam = Cameras.get_selected_room();
    SpookyEffects.update(cam_is_up, selected_cam);
    if (cam_is_up) {
        Cameras.update();
    } else {
        Graphics.update_office();
    }

    Animatronics.update(cam_is_up, selected_cam);
    Power.update(Equipment.get_usage());
    //TODO: reduce these to reduce comparisons run every frame

    update_in_game_clock();
    update_rng();

    //TODO oh nowww I see why I wanted to keep everything in here, to reduce comparisons for times when the multiple is the same

    increment_frame();
}

void tick_power_off() {
    Controls.update_office_power_off();
    Graphics.update_office(); // TODO update office power off?
    Animatronics.update_power_off();
    update_in_game_clock();
    update_rng();
    increment_frame();
}

void tick_main_menu() {
    Controls.update_menu();

    // TODO timing REG_BLDY = BLDY(rnd_max(16));

    if (FRAME_NUM % 5 == 0) { // TODO magic numbers (4.8f)
        // TODO set blip alpha to 12-25 rnd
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
    if (FRAME_NUM % 18 == 0) { // TODO magic number
        // TODO increment blip frame
        // if rnd 0,1,2 == 0 then show else hide
    }
    update_rng();
    increment_frame();
    // TODO move vsync to here?
}
