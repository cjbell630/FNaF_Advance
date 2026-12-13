#ifndef FNAF_ADVANCE_BACKGROUND_H
#define FNAF_ADVANCE_BACKGROUND_H

#include "frames/frame.h"
#include "palettes.h"

#define MAIN_CBB 0
#define MAIN_SBB 30

struct Background {
    const void* tiles_start;
    int tile_data_len;
    int cbb;
    const void* map_start;
    int map_data_len;
    int sbb;

    int bg_num;
    int size; // TODO technically tied to frames but here is prob fine
    int bpp; // TODO above
    int priority;
    enum PaletteNames palette;
};

enum BackgroundNames {
    BACKGROUND_MENU_FREDDY, BACKGROUND_MENU_MAIN_TEXT,
    BACKGROUND_NEWSPAPER,
    BACKGROUND_NIGHT_INTRO,
    BACKGROUND_OFFICE_BASE,
    BACKGROUND_END
};

struct BackgroundController {
    void (*set_main_menu)();
    void (*set_newspaper)();
    void (*set_night_intro)();
    void (*set_office)();
    void (*set_cams)();
    void (*load_frame)(const Frame* frame, const u16 cbb, const u16 sbb);
    void (*set_menu_frame)(int frame_num);
    void (*set_blend)(int level);
    
    void (*load_tiles)(enum BackgroundNames background_name);
    void (*set_and_load_tiles)(enum BackgroundNames background_name);
    void (*set_and_load_all)(enum BackgroundNames background_name);
    void (*set_and_load_with_pal)(enum BackgroundNames background_name);

    void (*set_offset)(enum BackgroundNames background_name, int x, int y);
};

extern struct BackgroundController Backgrounds;

#endif //FNAF_ADVANCE_BACKGROUND_H
