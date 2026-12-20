// The Gorman brothers' innkeeper-side Gorman (mm's EnGm). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gm/z_en_gm.h, as far as EnGm_ChangeAnim reads it.
#ifndef MM3D_Z_EN_GM_H
#define MM3D_Z_EN_GM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnGm {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x2E6];
    /* 0x56E */ s8 objectSlot;
    /* 0x56F */ char unk_56F[0x945];
    /* 0xEB4 */ f32 animPlaySpeed;
    /* 0xEB8 */ char unk_EB8[0x3C];
    /* 0xEF4 */ s32 animIndex;
} EnGm;

extern AnimationInfoS sEnGmAnimationInfo[]; // 0x00677B68, mm's sAnimationInfo

s32 EnGm_ChangeAnim(EnGm* self, PlayState* play, s32 animIndex); // 0x299B24

#ifdef __cplusplus
}
#endif

#endif
