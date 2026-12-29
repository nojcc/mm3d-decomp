// Ice smoke. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/effects/ovl_Effect_Ss_Ice_Smoke/z_eff_ss_ice_smoke.h, as far as the update reads it.
#ifndef MM3D_Z_EFF_SS_ICE_SMOKE_H
#define MM3D_Z_EFF_SS_ICE_SMOKE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

extern f32 D_00623C2C[8]; // four pairs of texture coordinates

u32 EffectSsIceSmoke_Init(PlayState* play, u32 index, EffectSs* self, void* initParamsx); // 0x476E6C
void FUN_004b5c40(PlayState* play, u32 index, EffectSs* effectSs);            // where mm has EffectSsIceSmoke_Draw
void EffectSsIceSmoke_Update(PlayState* play, u32 index, EffectSs* effectSs); // 0x4B5F00

#ifdef __cplusplus
}
#endif

#endif
