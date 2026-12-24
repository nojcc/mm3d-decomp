// The bombable wall of the Ocean Spider House. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Kin2_Bombwall/z_bg_kin2_bombwall.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_KIN2_BOMBWALL_H
#define MM3D_Z_BG_KIN2_BOMBWALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgKin2Bombwall;

typedef void (*BgKin2BombwallActionFunc)(struct BgKin2Bombwall*, PlayState*);

#define BG_KIN2_BOMBWALL_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

typedef struct BgKin2Bombwall {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ BgKin2BombwallActionFunc actionFunc;
    /* 0x268 */ s8 timer;
    /* 0x269 */ char unk_269[0x3];
    /* 0x26C */ void* model; // MM3D's: func_003B9C2C's
} BgKin2Bombwall;            // size = 0x270

extern InitChainEntry sBgKin2BombwallInitChain[];        // 0x0065DC00, mm's sInitChain
extern ColliderCylinderInit sBgKin2BombwallCylinderInit; // 0x0065DBB8, mm's sCylinderInit

void BgKin2Bombwall_Init(Actor* thisx, PlayState* play);         // 0x4C81F4
void BgKin2Bombwall_Wait(BgKin2Bombwall* self, PlayState* play); // 0x5837B4

#ifdef __cplusplus
}
#endif

#endif
