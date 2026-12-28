// Madame Aroma in cutscenes. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Al/z_dm_al.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_AL_H
#define MM3D_Z_DM_AL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DmAl {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xA94];
    /* 0xD18 */ u8 cueId;
    /* 0xD19 */ char unk_D19[0x3];
    /* 0xD1C */ s32 animIndex;
    /* 0xD20 */ s32 prevAnimIndex;
    /* 0xD24 */ s32 isCutscenePlaying;
} DmAl; // size = 0xD28

typedef enum MadameAromaAnimation {
    /* -1 */ MADAME_AROMA_ANIM_NONE = -1,
    /*  0 */ MADAME_AROMA_ANIM_0,
    /*  1 */ MADAME_AROMA_ANIM_MAX
} MadameAromaAnimation;

extern AnimationInfoS sDmAlAnimationInfo[]; // 0x00668CC4, mm's sAnimationInfo; not from C yet

void FUN_002d9370(Actor* thisx, PlayState* play); // 0x2D9370, mm's DmAl_Destroy
void FUN_0034f2b8(Actor* thisx, PlayState* play); // 0x34F2B8, mm's DmAl_Draw
void FUN_0051a74c(DmAl* self, PlayState* play);   // 0x51A74C, mm's DmAl_HandleCutscene

#ifdef __cplusplus
}
#endif

#endif
