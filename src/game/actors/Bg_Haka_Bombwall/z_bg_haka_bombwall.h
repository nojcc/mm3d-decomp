// The bombable wall in the Ikana graveyard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Haka_Bombwall/z_bg_haka_bombwall.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_HAKA_BOMBWALL_H
#define MM3D_Z_BG_HAKA_BOMBWALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgHakaBombwall;

typedef void (*BgHakaBombwallActionFunc)(struct BgHakaBombwall*, PlayState*);

#define BGHAKABOMBWALL_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

typedef struct BgHakaBombwall {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ BgHakaBombwallActionFunc actionFunc;
    /* 0x268 */ s8 csTimer;
    /* 0x269 */ char unk_269[0x3];
    /* 0x26C */ void* model; // MM3D's: func_003B9C2C's
} BgHakaBombwall;            // size = 0x270

extern InitChainEntry sBgHakaBombwallInitChain[];        // 0x0065CEEC, mm's sInitChain
extern ColliderCylinderInit sBgHakaBombwallCylinderInit; // 0x0065CEB4, mm's sCylinderInit

void BgHakaBombwall_Init(Actor* thisx, PlayState* play);  // 0x4C7C94
void FUN_00583730(BgHakaBombwall* self, PlayState* play); // 0x583730, mm's func_80BD6274: the action Init sets

#ifdef __cplusplus
}
#endif

#endif
