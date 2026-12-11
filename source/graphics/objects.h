#ifndef FNAF_ADVANCE_OBJECTS_H
#define FNAF_ADVANCE_OBJECTS_H
#include <tonc_memdef.h>
#include <tonc_types.h>

#include "images/sprites/menu/cursor_image.h"

#define PALBANK_BW 0
#define PALBANK_DOOR_L 1
#define PALBANK_DOOR_R 2

struct Object {
    const void *frame_start;
    int data_len; // the length of the framedata to copy
    int frame_len; // the space between the start of frame1 and frame2
    int num_frames;
    int obj_index; // unique per scene
    int tile_index; // unique per tileset
    int size; // TODO technically tied to frames but here is prob fine
    int shape; // TODO above
    int bpp; // TODO above
    int palbank;
};

enum ObjectNames {
    OBJECT_MENU_CURSOR, OBJECT_MENU_SIXTH_NIGHT, OBJECT_MENU_CUSTOM_NIGHT, OBJECT_MENU_NIGHT_MARKER,
    OBJECT_OFFICE_L_DOOR_TOP,OBJECT_OFFICE_L_DOOR_MIDDLE,OBJECT_OFFICE_L_DOOR_BOTTOM,
    OBJECT_OFFICE_R_DOOR_TOP,OBJECT_OFFICE_R_DOOR_MIDDLE,OBJECT_OFFICE_R_DOOR_BOTTOM,
    OBJECT_CAM_MINIMAP,
    //OBJECT_HUD_POWER_TENS, OBJECT_HUD_POWER_ONES, OBJECT_HUD_POWER_PERCENT,
    OBJECT_END
};

struct ObjectController {
    void (*load_tiles)(enum ObjectNames object_name, int frame_num);
    void (*set_and_load_tiles)(enum ObjectNames object_name, int frame_num);
    void (*set_and_load)(enum ObjectNames object_name);
    void (*set_and_load_with_pal)(enum ObjectNames object_name, int pal_num);

    void (*set_position)(enum ObjectNames object_name, int x, int y);
    void (*show)(enum ObjectNames object_name);
    void (*hide)(enum ObjectNames object_name);
};

extern struct ObjectController Objects;

#endif //FNAF_ADVANCE_OBJECTS_H
