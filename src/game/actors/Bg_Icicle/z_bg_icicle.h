// Icicles: stalactites and stalagmites. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Icicle/z_bg_icicle.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_ICICLE_H
#define MM3D_Z_BG_ICICLE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIcicle;

typedef void (*BgIcicleActionFunc)(struct BgIcicle*, PlayState*);

typedef enum {
    /* 0 */ ICICLE_STALAGMITE_RANDOM_DROP,
    /* 1 */ ICICLE_STALACTITE,
    /* 2 */ ICICLE_STALACTITE_REGROW,
    /* 3 */ ICICLE_STALAGMITE_FIXED_DROP
} BgIcicleMainType;

typedef struct BgIcicle {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgIcicleActionFunc actionFunc;
    /* 0x210 */ u8 unk_160; // mm's name, after its offset there
    /* 0x211 */ u8 unk_161;
    /* 0x212 */ s16 shiverTimer;
    /* 0x214 */ ColliderCylinder collider;
    /* 0x26C */ void* model; // MM3D's
} BgIcicle;

#define NA_SE_EV_ICE_SWING 0x100032A // MM3D's id; the name is mm's

void FUN_0056d108(BgIcicle* self, PlayState* play);  // 0x56D108 mm's BgIcicle_DoNothing, by its place in FUN_003c3e8c
void BgIcicle_Fall(BgIcicle* self, PlayState* play); // 0x5566C0
void BgIcicle_Break(BgIcicle* self, PlayState* play, f32 arg2); // 0x43EF24
void FUN_002faf1c(BgIcicle* self, PlayState* play);             // 0x2FAF1C mm's BgIcicle_Wait
void BgIcicle_Shiver(BgIcicle* self, PlayState* play);          // 0x5755A0
void BgIcicle_Regrow(BgIcicle* self, PlayState* play);          // 0x2A8130
void BgIcicle_Update(Actor* thisx, PlayState* play);            // 0x41AEBC

#ifdef __cplusplus
}
#endif

#endif
