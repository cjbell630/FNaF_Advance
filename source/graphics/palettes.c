#include "palettes.h"

#include <string.h>
#include <tonc_memmap.h>

#include "images/sprites/cam_map/cam_map.h"
#include "images/sprites/door/l_door.h"
#include "images/sprites/door/r_door.h"
#include "images/sprites/menu/cursor_image.h"


static const struct Palette palettes_data[PALETTE_END] = {
    // PALETTE_BW
    {&cursor_imagePal, cursor_imagePalLen, 0},
    // PALETTE_OFFICE_L_DOOR
    {&l_doorPal, l_doorPalLen, 1},
    // PALETTE_OFFICE_R_DOOR
    {&r_doorPal, r_doorPalLen, 2},
    // PALETTE_CAM_MINIMAP
    {&cam_mapPal,cam_mapPalLen, 0}
};

void palette_load(enum PaletteNames palette_name) {
    const struct Palette* data = &palettes_data[palette_name];
    memcpy(&pal_obj_bank[data->palbank], data->data_start, data->data_len);
}

int palette_get_palbank(enum PaletteNames palette_name) {
    return palettes_data[palette_name].palbank;
}

void palette_point_swap(enum PaletteNames palette_name, int index0, int index1) {
    int base_offset = palettes_data[palette_name].palbank * 16;
    COLOR color1 = pal_obj_mem[base_offset + index1];
    pal_obj_mem[base_offset + index1] = pal_obj_mem[base_offset + index0];
    pal_obj_mem[base_offset + index0] = color1;
}

// TODO maybe don't need
void palette_set_color(enum PaletteNames palette_name, int index, COLOR* color) {
    pal_obj_mem[palettes_data[palette_name].palbank * 16 + index] = *color;
}

struct PaletteController Palettes = {
    .load_palette = &palette_load,
    .point_swap = &palette_point_swap,
    .set_color = &palette_set_color,
    .get_palbank = &palette_get_palbank
};
