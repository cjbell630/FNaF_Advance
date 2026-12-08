#include "objects.h"

#include <string.h>
#include <tonc_oam.h>

/*
const struct ObjectFrame frame = {
    cursor_imageTiles,
    cursor_imageTilesLen
};
const struct ObjectFrame* frames = {&frame};


const struct Object OBJECT_CURSOR_2 = {
    .frames = &frames, .num_frames = 1,
    .obj_index = 0,
    .tile_index = 1,
    .size = ATTR1_SIZE_8x8,
    .shape = ATTR0_SQUARE,
    .bpp = ATTR0_4BPP,
    .palbank = 0
};

void object_load_tiles(struct Object *object, int frame_num) {
    memcpy(&tile_mem[4][object->tile_index], object->frames[frame_num]->tiles_start, object->frames[frame_num]->tiles_len);
}

void object_set(struct Object *object) {
    obj_set_attr(
        &oam_mem[0],
        ATTR0_REG | ATTR0_SQUARE | ATTR0_4BPP,
        ATTR1_SIZE_8x8,
        ATTR2_PALBANK(0) | ATTR2_ID(1) | ATTR2_PRIO(3)
    );
}

void object_set_and_load_tiles(struct Object *object, int frame_num) {
    object_set(object);
    object_load_tiles(object, frame_num);
}

void object_set_and_load(struct Object *object) {
    object_load_tiles(object, 0);
}

void object_set_and_load_with_pal(struct Object *object, int pal_num) {
    object_set(object);
    // TODO load pal
}*/

void object_set_pos(enum ObjectNames object_name, int x, int y) {
    obj_set_pos(&oam_mem[object_name], x, y);
}

void object_hide(enum ObjectNames object_name) {
    obj_hide(&oam_mem[object_name]);
}

void object_show(enum ObjectNames object_name) {
    obj_unhide(&oam_mem[object_name], ATTR0_REG); // TODO mode
}

struct ObjectController Objects = {
    /*
    .load_tiles = &object_load_tiles,
    .set_and_load_tiles = &object_set_and_load_tiles,
    .set_and_load = &object_set_and_load,
    .set_and_load_with_pal = &object_set_and_load_with_pal,*/
    .set_position = &object_set_pos,
    .show = &object_show,
    .hide = &object_hide
};
