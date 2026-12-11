#include "objects.h"

#include <string.h>
#include <tonc_oam.h>

#include "images/sprites/door/l_door.h"
#include "images/sprites/menu/menu_custom_night.h"
#include "images/sprites/menu/menu_night_marker.h"
#include "images/sprites/menu/menu_sixth_night.h"

// TODO change to typed enum?
static const struct Object objects_data[OBJECT_END] = {
    // OBJECT_CURSOR
    {
        &cursor_imageTiles, cursor_imageTilesLen, 1, 0,
        1, ATTR1_SIZE_8x8, ATTR0_SQUARE,ATTR0_4BPP, PALBANK_BW
    },
    // OBJECT_MENU_SIXTH_NIGHT
    {
        &menu_sixth_nightTiles, menu_sixth_nightTilesLen, 1, 1,
        4, ATTR1_SIZE_64x32, ATTR0_WIDE,ATTR0_4BPP, PALBANK_BW
    },
    // OBJECT_MENU_CUSTOM_NIGHT
    {
        &menu_custom_nightTiles, menu_custom_nightTilesLen, 1, 2,
        36, ATTR1_SIZE_64x32, ATTR0_WIDE,ATTR0_4BPP, PALBANK_BW
    },
    // OBJECT_MENU_NIGHT_MARKER
    {
        &menu_night_markerTiles, menu_night_markerTilesLen / 7, 7, 3,
        2, ATTR1_SIZE_16x8, ATTR0_WIDE,ATTR0_4BPP, PALBANK_BW
    },
    // OBJECT_OFFICE_L_DOOR_TOP
    {
        &l_doorTiles, l_doorTilesLen / 15, 15, 8,
        128, ATTR1_SIZE_64x64, ATTR0_SQUARE,ATTR0_4BPP, PALBANK_DOOR_L
    },
    // OBJECT_OFFICE_L_DOOR_MIDDLE
    {
        &l_doorTiles[1024], l_doorTilesLen / 15, 15, 9,
        128+64, ATTR1_SIZE_64x64, ATTR0_SQUARE,ATTR0_4BPP, PALBANK_DOOR_L
    },
    // OBJECT_OFFICE_L_DOOR_BOTTOM
    { // TODO this frame is technically half the length of the others, so you can fit more into memory if you can change the offset formula
        &l_doorTiles[2048], l_doorTilesLen / 15, 15, 10,
        128+128, ATTR1_SIZE_64x32, ATTR0_WIDE,ATTR0_4BPP, PALBANK_DOOR_L
    },

};

void object_load_tiles(enum ObjectNames object_name, int frame_num) {
    const struct Object* data = &objects_data[object_name];
    memcpy(&tile_mem[4][data->tile_index], &data->frame_start[frame_num*data->frame_len], data->frame_len);
}

void object_set(enum ObjectNames object_name) {
    const struct Object* data = &objects_data[object_name];
    obj_set_attr(
        &oam_mem[data->obj_index],
        ATTR0_REG | data->shape | data->bpp,
        data->size,
        ATTR2_PALBANK(data->palbank) | ATTR2_ID(data->tile_index) | ATTR2_PRIO(3)
    );
}

void object_set_and_load_tiles(enum ObjectNames object_name, int frame_num) {
    object_set(object_name);
    object_load_tiles(object_name, frame_num);
}

void object_set_and_load(enum ObjectNames object_name) {
    object_set(object_name);
    object_load_tiles(object_name, 0);
}

void object_set_and_load_with_pal(enum ObjectNames object_name, int pal_num) {
    object_set_and_load(object_name);
    // TODO load pal
}

void object_set_pos(enum ObjectNames object_name, int x, int y) {
    obj_set_pos(&oam_mem[objects_data[object_name].obj_index], x, y);
}

void object_hide(enum ObjectNames object_name) {
    obj_hide(&oam_mem[objects_data[object_name].obj_index]);
}

void object_show(enum ObjectNames object_name) {
    obj_unhide(&oam_mem[objects_data[object_name].obj_index], ATTR0_REG); // TODO mode
}


struct ObjectController Objects = {
    .load_tiles = &object_load_tiles,
    .set_and_load_tiles = &object_set_and_load_tiles,
    .set_and_load = &object_set_and_load,
    .set_and_load_with_pal = &object_set_and_load_with_pal,
    .set_position = &object_set_pos,
    .show = &object_show,
    .hide = &object_hide
};
