// Anju's mother in cutscenes. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Ah/z_dm_ah.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_AH_H
#define MM3D_Z_DM_AH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmAh;

typedef void (*DmAhActionFunc)(struct DmAh*, PlayState*);

#define OBJECT_AH_LIMB_MAX 16

typedef struct DmAh {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[OBJECT_AH_LIMB_MAX];
    /* 0x5C4 */ SkelJoint morphTable[OBJECT_AH_LIMB_MAX];
    /* 0x904 */ DmAhActionFunc actionFunc;
    /* 0x908 */ char unk_908[0x24];
    /* 0x92C */ u16 unk_92C;   // mm's unk_27C
    /* 0x92E */ u8 earlyCueId; // FUN_0051a588; FUN_0051a74c's cueId is at 0xD18
    /* 0x92F */ char unk_92F[0x1];
    /* 0x930 */ Actor* unk_930; // mm's unk_280: Anju, from DmAh_FindAnjuActor
    /* 0x934 */ char unk_934[0x10];
    /* 0x944 */ s32 earlyAnimIndex;
    /* 0x948 */ s32 earlyPrevAnimIndex;
    /* 0x94C */ s32 earlyIsCutscenePlaying;
    /* 0x950 */ char faceAnims[0x1F0]; // SkelAnime_SetFaceAnimations
    /* 0xB40 */ char unk_B40[0x154];
    /* 0xC94 */ DmAhActionFunc unk_C94;
    /* 0xC98 */ char unk_C98[0x3C];
    /* 0xCD4 */ s16 unk_CD4; // mm's unk_286, the blink timer
    /* 0xCD6 */ s16 unk_CD6; // mm's unk_284, the eye index
    /* 0xCD8 */ char unk_CD8[0x40];
    /* 0xD18 */ u8 cueId;
    /* 0xD19 */ char unk_D19[0x3];
    /* 0xD1C */ s32 animIndex;
    /* 0xD20 */ s32 prevAnimIndex;
    /* 0xD24 */ s32 isCutscenePlaying;
} DmAh;

#define ACTOR_DM_AN 0x22D // MM3D's id (DmAh_Init's search)

typedef enum {
    /* -1 */ DMAH_ANIM_NONE = -1,
    /*  0 */ DMAH_ANIM_0,
    /*  1 */ DMAH_ANIM_1,
    /*  2 */ DMAH_ANIM_MAX
} DmAhAnimation;

extern AnimationInfoS sDmAhAnimationInfo[];      // 0x00686C70, mm's sAnimationInfo; not from C yet
extern AnimationInfoS sDmAhCsAnimationInfo[];    // 0x00668CC4, the table FUN_0051a74c passes
extern AnimationInfoS sDmAhEarlyAnimationInfo[]; // 0x00668C70, the table FUN_0051a588 passes

void func_80C1D458(DmAh* self, PlayState* play); // 0x38F2D0
void FUN_0051a454(DmAh* self, PlayState* play);  // mm's DmAh_DoNothing; an empty function, one of many alike
void FUN_0051a588(DmAh* self, PlayState* play);  // mm's DmAh_HandleCutscene
void FUN_0051a74c(DmAh* self, PlayState* play);  // 0x51A74C, mm's DmAh_HandleCutscene

#ifdef __cplusplus
}
#endif

#endif
