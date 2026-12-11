#include "palettes.h"


static const struct Palette palettes_data[PALETTE_END] = {

};

void palette_load(enum PaletteNames palette_name) {
}

void palette_point_swap(enum PaletteNames palette_name, int index0, int index1) {
}

struct PaletteController Palettes = {
    .load_palette = &palette_load,
    .point_swap = &palette_point_swap
};
