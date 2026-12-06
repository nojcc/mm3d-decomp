// A wall of fire. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Fire_Wall/z_bg_fire_wall.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_FIRE_WALL_H
#define MM3D_Z_BG_FIRE_WALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgFireWall;

typedef void (*BgFireWallActionFunc)(struct BgFireWall*, PlayState*);

typedef struct BgFireWall {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ BgFireWallActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x2];
    /* 0x1FE */ s16 timer;
    /* 0x200 */ char unk_200[0xC];
    /* 0x20C */ f32 unk_20C; // mm's unk_158
} BgFireWall;

void func_809AC6C0(BgFireWall* self, PlayState* play); // 0x5589F0

#ifdef __cplusplus
}
#endif

#endif
