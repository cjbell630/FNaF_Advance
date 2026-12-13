#include "objects.h"

#include "images/sprites/door/l_door.h"
#include "images/sprites/door/r_door.h"
#include "images/sprites/menu/menu_custom_night.h"
#include "images/sprites/menu/menu_night_marker.h"
#include "images/sprites/menu/menu_sixth_night.h"
#include "images/sprites/menu/cursor_image.h"

#include <string.h>
#include <tonc_oam.h>
#include "debug.h"
#include "images/sprites/cam_map/cam_map.h"

// TODO change to typed enum?
static const struct Object objects_data[OBJECT_END] = {
    // OBJECT_CURSOR
    {
        &cursor_imageTiles, cursor_imageTilesLen, cursor_imageTilesLen, 1, 0,
        1, ATTR1_SIZE_8x8, ATTR0_SQUARE,ATTR0_4BPP, 3, PALETTE_BW
    },
    // OBJECT_MENU_SIXTH_NIGHT
    {
        &menu_sixth_nightTiles, menu_sixth_nightTilesLen, menu_sixth_nightTilesLen, 1, 1,
        4, ATTR1_SIZE_64x32, ATTR0_WIDE,ATTR0_4BPP, 3, PALETTE_BW
    },
    // OBJECT_MENU_CUSTOM_NIGHT
    {
        &menu_custom_nightTiles, menu_custom_nightTilesLen, menu_custom_nightTilesLen, 1, 2,
        36, ATTR1_SIZE_64x32, ATTR0_WIDE,ATTR0_4BPP, 3, PALETTE_BW
    },
    // OBJECT_MENU_NIGHT_MARKER
    {
        &menu_night_markerTiles, menu_night_markerTilesLen / 7, menu_night_markerTilesLen / 7, 7, 3,
        2, ATTR1_SIZE_16x8, ATTR0_WIDE,ATTR0_4BPP, 3, PALETTE_BW
    },
    // OBJECT_OFFICE_L_DOOR_TOP
    {
        &l_doorTiles, l_doorTilesLen / 30,l_doorTilesLen / 15, 15, 4,
        128, ATTR1_SIZE_64x64, ATTR0_SQUARE,ATTR0_4BPP, 3, PALETTE_OFFICE_L_DOOR
    },
    // OBJECT_OFFICE_L_DOOR_MIDDLE
    {
        &l_doorTiles[1024], l_doorTilesLen / 30,l_doorTilesLen / 15, 15, 5,
        128 + 64, ATTR1_SIZE_64x64, ATTR0_SQUARE,ATTR0_4BPP, 3, PALETTE_OFFICE_L_DOOR
    },
    // OBJECT_OFFICE_L_DOOR_BOTTOM
    {
        &l_doorTiles[2048], l_doorTilesLen / 60,l_doorTilesLen / 15, 15, 6,
        128 + 128, ATTR1_SIZE_64x32, ATTR0_WIDE,ATTR0_4BPP, 3, PALETTE_OFFICE_L_DOOR
    },
    // OBJECT_OFFICE_R_DOOR_TOP
    {
        &r_doorTiles, r_doorTilesLen / 30, r_doorTilesLen / 15, 15, 7,
        320 /*128+128+64*/, ATTR1_SIZE_64x64, ATTR0_SQUARE,ATTR0_4BPP, 3, PALETTE_OFFICE_R_DOOR
    },
    // OBJECT_OFFICE_R_DOOR_MIDDLE
    {
        &r_doorTiles[1024], r_doorTilesLen / 30, r_doorTilesLen / 15, 15, 8,
        320 + 64, ATTR1_SIZE_64x64, ATTR0_SQUARE,ATTR0_4BPP, 3, PALETTE_OFFICE_R_DOOR
    },
    // OBJECT_OFFICE_R_DOOR_BOTTOM
    {
        &r_doorTiles[2048], r_doorTilesLen / 60, r_doorTilesLen / 15, 15, 9,
        320 + 128, ATTR1_SIZE_64x32, ATTR0_WIDE,ATTR0_4BPP, 3, PALETTE_OFFICE_R_DOOR
    },
    // OBJECT_CAM_MINIMAP
    {
        &cam_mapTiles, cam_mapTilesLen,cam_mapTilesLen, 1, 0,
        50, ATTR1_SIZE_64x64, ATTR0_SQUARE, ATTR0_4BPP, 0, PALETTE_CAM_MINIMAP
    }
};

void object_load_tiles(enum ObjectNames object_name, int frame_num) {
    const struct Object* data = &objects_data[object_name];
    memcpy(&tile_mem[4][data->tile_index], &data->frame_start[frame_num * data->frame_len], data->data_len);
}

void object_set(enum ObjectNames object_name) {
    const struct Object* data = &objects_data[object_name];
    obj_set_attr(
        &oam_mem[data->obj_index],
        ATTR0_REG | data->shape | data->bpp,
        data->size,
        ATTR2_PALBANK(ObjectPalettes.get_palbank(data->palette)) | ATTR2_ID(data->tile_index) | ATTR2_PRIO(data->priority)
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

void object_set_and_load_with_pal(enum ObjectNames object_name) {
    object_set_and_load(object_name);
    ObjectPalettes.load_palette(objects_data[object_name].palette);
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
