// A wall of fire. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Fire_Wall/z_bg_fire_wall.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_FIRE_WALL_H
#define MM3D_Z_BG_FIRE_WALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BgFireWall {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ f32 unk_20C; // mm's unk_158
} BgFireWall;

#ifdef __cplusplus
}
#endif

#endif
