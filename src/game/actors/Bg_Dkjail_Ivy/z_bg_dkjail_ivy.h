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
} BgDkjailIvy;

void FUN_003b4d68(Actor* thisx, PlayState* play);                   // 0x3B4D68 mm's BgDkjailIvy_Destroy
void BgDkjailIvy_WaitForCut(BgDkjailIvy* self, PlayState* play);    // 0x2CC4A0
void BgDkjailIvy_BeginCutscene(BgDkjailIvy* self, PlayState* play); // 0x340724

#ifdef __cplusplus
}
#endif

#endif
