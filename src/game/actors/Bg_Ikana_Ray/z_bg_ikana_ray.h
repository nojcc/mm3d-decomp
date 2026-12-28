// A light ray in Ikana. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ikana_Ray/z_bg_ikana_ray.h, as far as the activation check reads it.
#ifndef MM3D_Z_BG_IKANA_RAY_H
#define MM3D_Z_BG_IKANA_RAY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIkanaRay;

typedef void (*BgIkanaRayActionFunc)(struct BgIkanaRay*, PlayState*);

typedef struct BgIkanaRay {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collision;
    /* 0x250 */ BgIkanaRayActionFunc actionFunc;
    /* 0x254 */ void* model; // MM3D's
} BgIkanaRay;

void FUN_002201d0(BgIkanaRay* self, PlayState* play);                        // 0x2201D0
void BgIkanaRay_Draw(Actor* thisx, PlayState* play);                         // 0x495DE8
void BgIkanaRay_UpdateCheckForActivation(BgIkanaRay* self, PlayState* play); // 0x5417E0
void FUN_0044dbbc(Actor* thisx, PlayState* play);                            // 0x44DBBC, mm's BgIkanaRay_Destroy

#ifdef __cplusplus
}
#endif

#endif
