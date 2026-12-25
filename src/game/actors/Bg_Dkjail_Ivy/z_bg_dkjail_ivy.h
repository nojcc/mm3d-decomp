// Cuttable ivy wall. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Dkjail_Ivy/z_bg_dkjail_ivy.h. ColliderCylinder is 0x58, so the action follows it at 0x264.
#ifndef MM3D_Z_BG_DKJAIL_IVY_H
#define MM3D_Z_BG_DKJAIL_IVY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgDkjailIvy;

typedef void (*BgDkjailIvyActionFunc)(struct BgDkjailIvy*, PlayState*);

typedef struct BgDkjailIvy {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ BgDkjailIvyActionFunc actionFunc;
    /* 0x268 */ s8 fadeOutTimer;
    /* 0x269 */ u8 alpha;
    /* 0x26C */ struct Model* model; // MM3D's, filled by FUN_001f4fec
} BgDkjailIvy;

#define BG_DKJAIL_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

extern ColliderCylinderInit sBgDkjailIvyCylinderInit; // 0x0065CB18, mm's sCylinderInit
extern InitChainEntry sBgDkjailIvyInitChain[];        // 0x0065CB50, mm's sInitChain

void BgDkjailIvy_WaitForCut(BgDkjailIvy* self, PlayState* play);    // 0x2CC4A0
void BgDkjailIvy_BeginCutscene(BgDkjailIvy* self, PlayState* play); // 0x340724

#ifdef __cplusplus
}
#endif

#endif
