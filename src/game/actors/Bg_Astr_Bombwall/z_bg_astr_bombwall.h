// An Astral Observatory wall that a bomb blast opens. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Astr_Bombwall/z_bg_astr_bombwall.h, as far as Standing reads it.
#ifndef MM3D_Z_BG_ASTR_BOMBWALL_H
#define MM3D_Z_BG_ASTR_BOMBWALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgAstrBombwall;

typedef void (*BgAstrBombwallActionFunc)(struct BgAstrBombwall*, PlayState*);

#define BGASTRBOMBWALL_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

typedef struct BgAstrBombwall {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgAstrBombwallActionFunc actionFunc;
    /* 0x210 */ ColliderTris collider;
    /* 0x230 */ char unk_230[0xBC];
    /* 0x2EC */ void* model; // MM3D's
} BgAstrBombwall;

void FUN_004e0bc4(Actor* thisx, PlayState* play);         // 0x4E0BC4
void FUN_005836d8(BgAstrBombwall* self, PlayState* play); // 0x5836D8, mm's BgAstrBombwall_Standing
void FUN_00443650(BgAstrBombwall* self, PlayState* play); // 0x443650, mm's BgAstrBombwall_Exploding
void FUN_004c7304(Actor* thisx, PlayState* play);         // 0x4C7304, mm's BgAstrBombwall_Destroy

#ifdef __cplusplus
}
#endif

#endif
