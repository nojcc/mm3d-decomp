// A wall of fire that rises while the player is near. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Spout_Fire/z_bg_spout_fire.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_SPOUT_FIRE_H
#define MM3D_Z_BG_SPOUT_FIRE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgSpoutFire;

typedef void (*BgSpoutFireActionFunc)(struct BgSpoutFire*, PlayState*);

typedef struct BgSpoutFire {
    /* 0x000 */ DynaPolyActor dyna; // mm's is an Actor: MM3D's fire has a collision mesh
    /* 0x20C */ BgSpoutFireActionFunc actionFunc;
    /* 0x210 */ s16 timer;
    /* 0x212 */ s16 flameTexIndex;
    /* 0x214 */ ColliderCylinder collider;
    /* 0x26C */ void* model; // MM3D's: func_003B9C2C's
} BgSpoutFire;               // size = 0x270

extern CollisionCheckInfoInit sBgSpoutFireColChkInfoInit; // 0x0065E3AC, mm's sColChkInfoInit
extern ColliderCylinderInit sBgSpoutFireCylinderInit;     // 0x0065E3B4, mm's sCylinderInit

void BgSpoutFire_Init(Actor* thisx, PlayState* play);   // 0x473FB8
void func_80A60C94(BgSpoutFire* self, PlayState* play); // 0x570AC4
void func_80A60CDC(BgSpoutFire* self, PlayState* play); // 0x33720C
void BgSpoutFire_Draw(Actor* thisx, PlayState* play);   // 0x4B4BA8

#ifdef __cplusplus
}
#endif

#endif
