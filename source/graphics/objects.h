#ifndef FNAF_ADVANCE_OBJECTS_H
#define FNAF_ADVANCE_OBJECTS_H
#include <tonc_memdef.h>
#include <tonc_types.h>

#include "images/sprites/menu/cursor_image.h"
/*
struct ObjectFrame {
    const unsigned short* tiles_start;
    int tiles_len;
};

struct Object {
    const struct ObjectFrame** frames;
    u8 num_frames;
    u8 obj_index; // unique per scene
    u8 tile_index; // unique per tileset
    u8 size; // TODO technically tied to frames but here is prob fine
    u8 shape; // TODO above
    u8 bpp; // TODO above
    u8 palbank;
};

extern const struct Object OBJECT_CURSOR_2;*/

enum ObjectNames {
    OBJECT_CURSOR, OBJECT_MENU_SIXTH_NIGHT, OBJECT_MENU_CUSTOM_NIGHT, OBJECT_MENU_NIGHT_MARKER
};

struct ObjectController {
    /*
    void (*load_tiles)(struct Object* object, int frame_num);
    void (*set_and_load_tiles)(struct Object* object, int frame_num);
    void (*set_and_load)(struct Object* object);
    void (*set_and_load_with_pal)(struct Object* object, int pal_num);*/

    void (*set_position)(enum ObjectNames object_name, int x, int y);
    void (*show)(enum ObjectNames object_name);
    void (*hide)(enum ObjectNames object_name);
};

extern struct ObjectController Objects;

#endif //FNAF_ADVANCE_OBJECTS_H
