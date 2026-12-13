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
        0, BG_REG_64x64, BG_4BPP, 3, PALETTE_MENU_FREDDY
    },
    // BACKGROUND_MENU_MAIN_TEXT
    {
        &menu_textTiles, menu_textTilesLen, 11,
        &menu_textMap, menu_textMapLen, 18,
        1, BG_REG_64x64, BG_4BPP, 2, PALETTE_BW
    },
    /*
    // BACKGROUND_NEWSPAPER
    {
        &newspaperTiles, newspaperTilesLen, 0,
        &newspaperMap, newspaperMapLen, 28,
        0, BG_REG_32x32, BG_4BPP, 3, PALETTE_BW
    },*/
};

void background_set_offset(enum BackgroundNames background_name, int x, int y) {
    const int bg_num = backgrounds_data[background_name].bg_num;
    REG_BGHOFS(bg_num) = x;
    REG_BGVOFS(bg_num) = y;
}

void background_set(enum BackgroundNames background_name) {
    const struct Background* data = &backgrounds_data[background_name];
    REG_BGCNT[data->bg_num] = BG_PRIO(data->priority) | BG_CBB(data->cbb) | BG_SBB(data->sbb) | data->bpp | data->size;
    background_set_offset(background_name, 0, 0);
}

void background_load_tiles(enum BackgroundNames background_name) {
    const struct Background* data = &backgrounds_data[background_name];
    // TODO dma3_copy vs memcopy what's the difference?
    memcpy(&tile_mem[data->cbb][0], data->tiles_start, data->tile_data_len);
}

void background_load_palette(enum BackgroundNames background_name) {
    BackgroundPalettes.load_palette(backgrounds_data[background_name].palette);
}


void background_load_map(enum BackgroundNames background_name) {
    const struct Background* data = &backgrounds_data[background_name];
    memcpy(&se_mem[data->sbb][0], data->map_start, data->map_data_len);
}

void background_set_and_load_all(enum BackgroundNames background_name) {
    background_set(background_name);
    background_load_palette(background_name);
    background_load_tiles(background_name);
    background_load_map(background_name);
}

/**/

void background_settings_newspaper() {
    Backgrounds.set_blend(0); // TODO change to reset function
    //Backgrounds.set_and_load_all(BACKGROUND_NEWSPAPER);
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
    .set_and_load_all = &background_set_and_load_all,

    .set_newspaper = &background_settings_newspaper,
    .set_night_intro = &background_settings_night_intro,
    .set_office = &background_settings_office,
    .set_cams = &background_set_cams,
    .load_frame = &background_load_frame,
    .set_menu_frame = &background_set_menu_frame,
    .set_blend = &background_set_blend
};
