// Anju's grandma in the credits cutscene. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Nb/z_dm_nb.h, as far as DmNb_HandleCutscene reads it.
// The cutscene fields sit at 0x5C8, which is where an 8-limb skeleton (mm's NB_LIMB_MAX) lands in MM3D.
// Madame Aroma's 27 limbs would put them much later.
#ifndef MM3D_Z_DM_NB_H
#define MM3D_Z_DM_NB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DmNb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x348];
    /* 0x5C8 */ u8 cueId;
    /* 0x5C9 */ char unk_5C9[0x3];
    /* 0x5CC */ s32 animIndex;
    /* 0x5D0 */ s32 prevAnimIndex;
    /* 0x5D4 */ s32 isCutscenePlaying;
} DmNb;

extern AnimationInfoS sDmNbAnimationInfo[]; // 0x00669ECC

void FUN_0051dc20(DmNb* self, PlayState* play); // 0x51DC20, mm's DmNb_HandleCutscene

#ifdef __cplusplus
}
#endif

#endif
