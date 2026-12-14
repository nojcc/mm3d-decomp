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
} BgAstrBombwall;

void FUN_00582154(BgAstrBombwall* self, PlayState* play);             // 0x582154, mm's BgAstrBombwall_Standing
void FUN_005836d8(BgAstrBombwall* self, PlayState* play);             // 0x5836D8, the other copy of that shape
void BgAstrBombwall_Exploding(BgAstrBombwall* self, PlayState* play); // 0x44334C
void FUN_00443650(BgAstrBombwall* self, PlayState* play);             // 0x443650, the action FUN_005836d8 stores

#ifdef __cplusplus
}
#endif

#endif
