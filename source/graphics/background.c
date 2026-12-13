#include "background.h"
#include "bg_pal_handler.h"

#include "images/backgrounds/menu/menu_background.h"
#include "images/backgrounds/menu/menu_text.h"
#include "images/backgrounds/newspaper/newspaper.h"
#include "images/backgrounds/transition/night.h"

#include <string.h>
#include <tonc_core.h>
#include <tonc_memdef.h>
#include <tonc_memmap.h>
#include "const/tonc_ext.h"


const int NEWSPAPER_PB = 1;
const int NEWSPAPER_CBB = 0;
const int NEWSPAPER_SBB = 28;

static const struct Background backgrounds_data[BACKGROUND_END] = {
    // BACKGROUND_MENU_FREDDY
    {
        &menu_backgroundTiles, menu_backgroundTilesLen, 0,
        &menu_backgroundMap, menu_backgroundMapLen, 13,
        0, BG_REG_64x64, BG_4BPP, 3
    },
    // BACKGROUND_MENU_MAIN_TEXT
    {
        &menu_textTiles, menu_textTilesLen, 11,
        &menu_textMap, menu_textMapLen, 18,
        1, BG_REG_64x64, BG_4BPP, 2
    },
};


void background_set(enum BackgroundNames background_name) {
    const struct Background* data = &backgrounds_data[background_name];
    REG_BGCNT[data->bg_num] = BG_PRIO(data->priority) | BG_CBB(data->cbb) | BG_SBB(data->sbb) | data->bpp | data->size;
}

void background_load_tiles(enum BackgroundNames background_name) {
    const struct Background* data = &backgrounds_data[background_name];
    // TODO dma3_copy vs memcopy what's the difference?
    REG_BGCNT[data->bg_num] = BG_PRIO(data->priority) | BG_CBB(data->cbb) | BG_SBB(data->sbb) | data->bpp | data->size;
}


/**/

void background_settings_main_menu() {
    memcpy(pal_bg_mem, menu_backgroundPal, menu_backgroundPalLen);
    memcpy(&tile_mem[0][0], menu_backgroundTiles, menu_backgroundTilesLen);
    memcpy(&se_mem[13][0], menu_backgroundMap, menu_backgroundMapLen);
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    //REG_BG0CNT = BG_PRIO(3) | BG_CBB(0) | BG_SBB(13) | BG_4BPP | BG_REG_64x64;
    background_set(BACKGROUND_MENU_FREDDY);

    memcpy(&pal_bg_mem[16], menu_textPal, menu_textPalLen);
    memcpy(&tile_mem[11][0], menu_textTiles, menu_textTilesLen);
    memcpy(&se_mem[18][0], menu_textMap, menu_textMapLen);
    //REG_BG1CNT = BG_PRIO(3) | BG_CBB(11) | BG_SBB(18) | BG_4BPP | BG_REG_64x64;
    background_set(BACKGROUND_MENU_MAIN_TEXT);
    REG_BLDCNT = BLD_TOP(BLD_BG0) | BLD_BLACK;
}

void background_settings_newspaper() {
    Backgrounds.set_blend(0); // TODO change to reset function
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0; // load newspaper into memory
    // Load palette
    load_bg_pal(newspaperPal, newspaperPalLen, NEWSPAPER_PB);
    set_bg_palbank(NEWSPAPER_PB);

    // Load tiles into CBB 0
    memcpy(&tile_mem[NEWSPAPER_CBB][0], newspaperTiles, newspaperTilesLen);

    // Load map into SBB 30
    memcpy(&se_mem[NEWSPAPER_SBB][0], newspaperMap, newspaperMapLen);
    REG_BG0CNT = BG_CBB(NEWSPAPER_CBB) | BG_SBB(NEWSPAPER_SBB) | BG_4BPP | BG_REG_32x32;
}

void background_settings_night_intro() {
    Backgrounds.set_blend(0); // TODO change to reset function
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0; // load newspaper into memory
    // Load palette
    memcpy(pal_bg_mem, nightPal, nightPalLen);

    // Load tiles into CBB 0
    memcpy(&tile_mem[NEWSPAPER_CBB][0], nightTiles, nightTilesLen);

    // Load map into SBB 30
    memcpy(&se_mem[NEWSPAPER_SBB][0], nightMap, nightMapLen);
    REG_BG0CNT = BG_CBB(NEWSPAPER_CBB) | BG_SBB(NEWSPAPER_SBB) | BG_8BPP | BG_REG_32x32;
}

void background_settings_office() {
    REG_BG3HOFS = 0;
    // TODO might need to reaffirm this in switching functions
    REG_BG0CNT = BG_PRIO(3) | BG_CBB(MAIN_CBB) | BG_SBB(MAIN_SBB) | BG_8BPP | BG_REG_64x32;
}

void background_set_cams() {
    REG_BG3HOFS = 0;
    // TODO might need to reaffirm this in switching functions
    REG_BG1CNT = BG_PRIO(2) | BG_CBB(MAIN_CBB) | BG_SBB(MAIN_SBB) | BG_8BPP | BG_REG_64x64;
}

void background_set_menu_frame(int frame_num) {
    switch (frame_num) {
        case 1: // TODO enums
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


void background_load_frame(const Frame* frame, const u16 cbb, const u16 sbb) {
    dma3_cpy(&pal_bg_mem[0], frame->palette, frame->palette_length);
    dma3_cpy(&tile_mem[cbb][0], frame->tiles, frame->tiles_length);
    dma3_cpy(&se_mem[sbb][0], frame->screen_entry, frame->screen_entry_length);
}

void background_set_blend(int level) {
    REG_BLDY = BLDY(level);
}

// TODO reset background function

struct BackgroundController Backgrounds = {
    .set_main_menu = &background_settings_main_menu,
    .set_newspaper = &background_settings_newspaper,
    .set_night_intro = &background_settings_night_intro,
    .set_office = &background_settings_office,
    .set_cams = &background_set_cams,
    .load_frame = &background_load_frame,
    .set_menu_frame = &background_set_menu_frame,
    .set_blend = &background_set_blend
};
