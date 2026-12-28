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
    /* 0x1FC */ s16 texIndex;
    /* 0x1FE */ s16 timer;
    /* 0x200 */ s16 unk_14C; // mm's name, after its offset there
    /* 0x202 */ char unk_202[0xA];
    /* 0x20C */ f32 unk_20C; // mm's unk_158
    /* 0x210 */ f32 unk_15C; // mm's name, after its offset there
    /* 0x214 */ f32 unk_160; // mm's name, after its offset there
    /* 0x218 */ ColliderCylinder collider;
    /* 0x270 */ struct Model* model; // MM3D's
} BgFireWall;

void func_809AC638(BgFireWall* self, PlayState* play); // 0x56FF08
void func_809AC6C0(BgFireWall* self, PlayState* play); // 0x5589F0
void BgFireWall_Draw(Actor* thisx, PlayState* play);   // 0x4953F8
void BgFireWall_Init(Actor* thisx, PlayState* play);   // 0x44D30C
void FUN_0044d44c(Actor* thisx, PlayState* play);      // 0x44D44C, mm's BgFireWall_Destroy

#ifdef __cplusplus
}
#endif

#endif
