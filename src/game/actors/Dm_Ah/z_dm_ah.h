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
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ SkelJoint jointTable[OBJECT_AH_LIMB_MAX];
    /* 0x5C4 */ SkelJoint morphTable[OBJECT_AH_LIMB_MAX];
    /* 0x904 */ DmAhActionFunc actionFunc;
    /* 0x908 */ char unk_908[0x24];
    /* 0x92C */ u16 unk_92C; // mm's unk_27C
    /* 0x92E */ char unk_92E[0x2];
    /* 0x930 */ Actor* unk_930; // mm's unk_280: Anju, from DmAh_FindAnjuActor
    /* 0x934 */ char unk_934[0x10];
    /* 0x944 */ s32 animIndex;
    /* 0x948 */ char unk_948[0x8];
    /* 0x950 */ char faceAnims[0x1F0]; // SkelAnime_SetFaceAnimations
} DmAh;

#define ACTOR_DM_AN 0x22D // MM3D's id (DmAh_Init's search)

extern AnimationInfoS sDmAhAnimationInfo[]; // 0x00686C70, mm's sAnimationInfo; not from C yet

void FUN_0051a454(DmAh* self, PlayState* play); // mm's DmAh_DoNothing; an empty function, one of many alike
void FUN_0051a588(DmAh* self, PlayState* play); // mm's DmAh_HandleCutscene

#ifdef __cplusplus
}
#endif

#endif
