// A bombable floor tile in Stone Tower Temple. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ikana_Bombwall/z_bg_ikana_bombwall.h.
// MM3D's collider follows the dyna actor, and the model follows the action.
#ifndef MM3D_Z_BG_IKANA_BOMBWALL_H
#define MM3D_Z_BG_IKANA_BOMBWALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIkanaBombwall;

typedef void (*BgIkanaBombwallActionFunc)(struct BgIkanaBombwall*, PlayState*);

#define BGIKANABOMBWALL_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define BGIKANABOMBWALL_GET_100(thisx) (((u16)(thisx)->params >> 8) & 1)

typedef struct BgIkanaBombwall {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ BgIkanaBombwallActionFunc actionFunc;
    /* 0x268 */ s8 unk_1AC; // mm's unk_1AC
    /* 0x269 */ char unk_269[0x3];
    /* 0x26C */ void* model;
} BgIkanaBombwall;

extern InitChainEntry sBgIkanaBombwallInitChain[];     // 0x0065D364
extern ColliderCylinderInit sBgIkanaBombwallCylinder1; // 0x0065D2F4, mm's sCylinderInit1
extern ColliderCylinderInit sBgIkanaBombwallCylinder2; // 0x0065D32C, mm's sCylinderInit2

void func_80BD4F2C(BgIkanaBombwall* self, PlayState* play); // 0x288AD4
void FUN_0028428c(BgIkanaBombwall* self, PlayState* play);  // 0x28428C, mm's func_80BD4F9C
void FUN_0046dbd4(BgIkanaBombwall* self, PlayState* play);  // 0x46DBD4, mm's func_80BD503C
void BgIkanaBombwall_Init(Actor* thisx, PlayState* play);   // 0x4D5A18
void func_80BD5134(BgIkanaBombwall* self, PlayState* play); // 0x445724

#ifdef __cplusplus
}
#endif

#endif
