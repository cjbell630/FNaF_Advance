#ifndef FNAF_ADVANCE_PALETTES_H
#define FNAF_ADVANCE_PALETTES_H

#include <tonc_types.h>

struct Palette {
    const void* data_start;
    int data_len;
    int palbank;
};

enum PaletteNames {
    PALETTE_MENU_FREDDY,
    PALETTE_BW,
    PALETTE_NEWSPAPER,
    PALETTE_OFFICE_BG,
    PALETTE_OFFICE_L_DOOR, PALETTE_OFFICE_R_DOOR,
    PALETTE_CAM_MINIMAP,
    PALETTE_END
};

struct PaletteController {
    void (*load_palette)(enum PaletteNames palette_name);
    int (*get_palbank)(enum PaletteNames palette_name);
    void (*point_swap)(enum PaletteNames palette_name, int index0, int index1);
    void (*set_color)(enum PaletteNames palette_name, int index, COLOR* color);
};

extern struct PaletteController ObjectPalettes;
extern struct PaletteController BackgroundPalettes;

#endif //FNAF_ADVANCE_PALETTES_H
