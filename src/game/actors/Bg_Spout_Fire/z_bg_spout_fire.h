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
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ BgSpoutFireActionFunc actionFunc;
    /* 0x210 */ s16 timer;
    /* 0x212 */ char unk_212[0x5A];
    /* 0x26C */ void* model; // MM3D's
} BgSpoutFire;

void func_80A60C94(BgSpoutFire* self, PlayState* play); // 0x570AC4
void func_80A60CDC(BgSpoutFire* self, PlayState* play); // 0x33720C
void BgSpoutFire_Draw(Actor* thisx, PlayState* play);   // 0x4B4BA8

#ifdef __cplusplus
}
#endif

#endif
