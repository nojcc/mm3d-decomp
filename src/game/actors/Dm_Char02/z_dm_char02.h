// The Ocarina of Time dropped on the Clock Tower. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char02/z_dm_char02.h, as far as DmChar02_HandleCutscene reads it.
#ifndef MM3D_Z_DM_CHAR02_H
#define MM3D_Z_DM_CHAR02_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar02;

typedef enum DmChar02Animation {
    /* 0 */ DMCHAR02_ANIM_HIT_GROUND,
    /* 1 */ DMCHAR02_ANIM_TURN_AROUND,
    /* 2 */ DMCHAR02_ANIM_JUGGLE,
    /* 3 */ DMCHAR02_ANIM_FALL
} DmChar02Animation;

typedef struct DmChar02 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x13C];
    /* 0x3C4 */ s16 animIndex;
} DmChar02; // size = 0x3C6 (at least)

extern AnimationInfo D_00669AE8[]; // 0x00669AE8, mm's sAnimationInfo

void DmChar02_HandleCutscene(DmChar02* self, PlayState* play); // 0x2CD81C

#ifdef __cplusplus
}
#endif

#endif
