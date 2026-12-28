// The fence in the Oceanside Spider House. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Kin2_Fence/z_bg_kin2_fence.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_KIN2_FENCE_H
#define MM3D_Z_BG_KIN2_FENCE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgKin2Fence;

typedef void (*BgKin2FenceActionFunc)(struct BgKin2Fence*, PlayState*);

typedef struct BgKin2Fence {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderJntSph collider;
    /* 0x22C */ ColliderJntSphElement colliderElements[4];
    /* 0x36C */ BgKin2FenceActionFunc actionFunc;
    /* 0x370 */ s8 masksHit;
    /* 0x371 */ s8 cooldownTimer;
    /* 0x372 */ s8 waitBeforeOpenTimer;
} BgKin2Fence;

void BgKin2Fence_DoNothing(BgKin2Fence* self, PlayState* play);        // 0x541010
void BgKin2Fence_HandleMaskCode(BgKin2Fence* self, PlayState* play);   // 0x3819FC
void BgKin2Fence_PlayOpenCutscene(BgKin2Fence* self, PlayState* play); // 0x340ADC
void FUN_004b47b0(Actor* thisx, PlayState* play);                      // 0x4B47B0, mm's BgKin2Fence_Update

extern Color_RGBA8 D_80B6E870;               // 0x0065DCF0: BgKin2Fence_SpawnEyeSparkles's sPrimColor
extern Color_RGBA8 D_80B6E874;               // 0x0065DCF4: BgKin2Fence_SpawnEyeSparkles's sEnvColor
extern Vec3f sEyeSparkleSpawnPositions[][2]; // 0x0065DD08

#ifdef __cplusplus
}
#endif

#endif
