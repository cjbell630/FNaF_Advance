#include "ctrl/game_state.h"
#include "util/util.h"

// kinda dumb but necessary for compilation
enum GamePhases GAME_PHASE;
enum Progress GAME_PROGRESS;
u8 NIGHT_NUM;
int FRAME_NUM;
enum Jumpscares JUMPSCARER;
bool SHOW_CAM_ANIM_ON_JUMPSCARE;

// TODO couldn't this be the screen_entry_length of a night 32400 frames which would fit in 2 bytes?
const int FRAME_MAX = 130881600; // the LCM of all frame intervals, to avoid massive nums in memory


bool frame_multiple(const int factor) {
    return FRAME_NUM % factor == 0;
}

void increment_frame() {
    FRAME_NUM = (FRAME_NUM + 1) % FRAME_MAX;
}

void reset_game_state() {
    GAME_PHASE = MENU_HOME;
    NIGHT_NUM = 0;
}

void load_progress() {
    // TODO
    NIGHT_NUM = 5;
    GAME_PROGRESS = BEAT_NIGHT_5;
    // TODO load unlocks, etc
}