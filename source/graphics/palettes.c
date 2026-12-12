#include "palettes.h"

#include <string.h>
#include <tonc_memmap.h>

#include "images/sprites/cam_map/cam_map.h"


static const struct Palette palettes_data[PALETTE_END] = {
    {},
    {},
    {},
    {&cam_mapPal,cam_mapPalLen, 0}
};

void palette_load(enum PaletteNames palette_name) {
    const struct Palette* data = &palettes_data[palette_name];
    memcpy(&pal_obj_bank[data->palbank], data->data_start, data->data_len);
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
    .set_color = &palette_set_color
};
