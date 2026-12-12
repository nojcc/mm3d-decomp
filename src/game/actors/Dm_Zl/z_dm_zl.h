// Zelda, in the Chamber of Giants. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Zl/z_dm_zl.h, as far as DmZl_Init reads it.
#ifndef MM3D_Z_DM_ZL_H
#define MM3D_Z_DM_ZL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmZl;

typedef void (*DmZlActionFunc)(struct DmZl*, PlayState*);

typedef enum DmZlAnimation {
    /* 0 */ ZELDA_ANIM_FACING_AWAY
} DmZlAnimation;

typedef struct DmZl {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x9C4];
    /* 0xC44 */ DmZlActionFunc actionFunc;
    /* 0xC48 */ char unk_C48[0x58];
    /* 0xCA0 */ s16 animIndex;
    /* 0xCA2 */ char unk_CA2[0x8];
    /* 0xCAA */ s16 unk_2BA; // mm's name
    /* 0xCAC */ char unk_CAC[0x18];
    /* 0xCC4 */ u8 faceAnims; // the face-animation block SkelAnime_SetFaceAnimations takes
} DmZl;

void DmZl_Init(Actor* thisx, PlayState* play);    // 0x2D94C0
void DmZl_DoNothing(DmZl* self, PlayState* play); // 0x258DF8

#ifdef __cplusplus
}
#endif

#endif
