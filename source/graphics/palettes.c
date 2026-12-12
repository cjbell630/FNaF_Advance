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
    const struct Palette *data = &palettes_data[palette_name];
    memcpy(&pal_obj_bank[data->palbank], data->data_start, data->data_len);
}

void palette_point_swap(enum PaletteNames palette_name, int index0, int index1) {
}

void palette_set_color(enum PaletteNames palette_name, int index, void *color) {
}

struct PaletteController Palettes = {
    .load_palette = &palette_load,
    .point_swap = &palette_point_swap,
    .set_color = &palette_set_color
};
