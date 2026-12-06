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
    /* 0x20C */ char unk_20C[0x160];
    /* 0x36C */ BgKin2FenceActionFunc actionFunc;
    /* 0x370 */ char unk_370[0x2];
    /* 0x372 */ s8 waitBeforeOpenTimer;
} BgKin2Fence;

void BgKin2Fence_DoNothing(BgKin2Fence* self, PlayState* play); // 0x541010

#ifdef __cplusplus
}
#endif

#endif
