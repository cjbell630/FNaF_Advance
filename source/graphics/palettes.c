#include "palettes.h"

#include <string.h>
#include <tonc_memmap.h>

#include "images/backgrounds/menu/menu_background.h"
#include "images/backgrounds/newspaper/newspaper.h"
#include "images/sprites/cam_map/cam_map.h"
#include "images/sprites/door/l_door.h"
#include "images/sprites/door/r_door.h"
#include "images/sprites/menu/cursor_image.h"


static const struct Palette palettes_data[PALETTE_END] = {
    // PALETTE_MENU_FREDDY
    {&menu_backgroundPal, menu_backgroundPalLen, 0},
    // PALETTE_BW
    {&cursor_imagePal, cursor_imagePalLen, 1},
    // PALETTE_NEWSPAPER
    {&newspaperPal, newspaperPalLen, 0},
    // PALETTE_OFFICE_BG
    {},
    // PALETTE_OFFICE_L_DOOR
    {&l_doorPal, l_doorPalLen, 1},
    // PALETTE_OFFICE_R_DOOR
    {&r_doorPal, r_doorPalLen, 2},
    // PALETTE_CAM_MINIMAP
    {&cam_mapPal,cam_mapPalLen, 0}
};

int palette_get_palbank(enum PaletteNames palette_name) {
    return palettes_data[palette_name].palbank;
}

/* BEGIN TARGETED GENERIC FUNCS */

void palette_load(PALBANK* target, enum PaletteNames palette_name) {
    const struct Palette* data = &palettes_data[palette_name];
    memcpy(&target[data->palbank], data->data_start, data->data_len);
}

void palette_point_swap(COLOR* target, enum PaletteNames palette_name, int index0, int index1) {
    int base_offset = palettes_data[palette_name].palbank * 16;
    COLOR color1 = target[base_offset + index1];
    target[base_offset + index1] = target[base_offset + index0];
    target[base_offset + index0] = color1;
}

// TODO maybe don't need
void palette_set_color(COLOR* target, enum PaletteNames palette_name, int index, COLOR* color) {
    target[palettes_data[palette_name].palbank * 16 + index] = *color;
}

/* END TARGETED GENERIC FUNCS */

/* BEGIN OBJECT PAL */

void palette_obj_load(enum PaletteNames palette_name) {
    palette_load(pal_obj_bank, palette_name);
}

void palette_obj_point_swap(enum PaletteNames palette_name, int index0, int index1) {
    palette_point_swap(pal_obj_mem, palette_name, index0, index1);
}

void palette_obj_set_color(enum PaletteNames palette_name, int index, COLOR* color) {
    palette_set_color(pal_obj_mem, palette_name, index, color);
}

struct PaletteController ObjectPalettes = {
    .load_palette = &palette_obj_load,
    .point_swap = &palette_obj_point_swap,
    .set_color = &palette_obj_set_color,
    .get_palbank = &palette_get_palbank
};

/* END OBJECT PAL */


/* BEGIN BACKGROUND PAL */

void palette_bg_load(enum PaletteNames palette_name) {
    palette_load(pal_bg_bank, palette_name);
}

void palette_bg_point_swap(enum PaletteNames palette_name, int index0, int index1) {
    palette_point_swap(pal_bg_mem, palette_name, index0, index1);
}

void palette_bg_set_color(enum PaletteNames palette_name, int index, COLOR* color) {
    palette_set_color(pal_bg_mem, palette_name, index, color);
}

struct PaletteController BackgroundPalettes = {
    .load_palette = &palette_bg_load,
    .point_swap = &palette_bg_point_swap,
    .set_color = &palette_bg_set_color,
    .get_palbank = &palette_get_palbank
};

/* END BACKGROUND PAL */
