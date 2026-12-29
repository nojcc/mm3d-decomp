// The unused Tatl and Tael. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char04/z_dm_char04.h, as far as DmChar04_HandleCutscene reads it.
#ifndef MM3D_Z_DM_CHAR04_H
#define MM3D_Z_DM_CHAR04_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar04;

typedef enum DmChar04Animation {
    /* 0 */ DMCHAR04_ANIM_0,
    /* 1 */ DMCHAR04_ANIM_1
} DmChar04Animation;

typedef struct DmChar04 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x2AC];
    /* 0x530 */ u8 cueId;
    /* 0x531 */ u8 animIndex;
} DmChar04; // size = 0x532 (at least)

extern AnimationInfo D_00669BA0[]; // mm's sAnimationInfo

void FUN_002cd9ec(DmChar04* self, PlayState* play); // 0x2CD9EC, mm's DmChar04_HandleCutscene

#ifdef __cplusplus
}
#endif

#endif
