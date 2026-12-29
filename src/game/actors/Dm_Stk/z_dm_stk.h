// The Skull Kid in cutscenes. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Stk/z_dm_stk.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_STK_H
#define MM3D_Z_DM_STK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmStk;

typedef void (*DmStkActionFunc)(struct DmStk*, PlayState*);

#define SK_ANIM_CALL_DOWN_MOON_LOOP 33     // mm's SK_ANIM_CALL_DOWN_MOON_LOOP
#define SK_ANIM_FLOATING_ARMS_CROSSED 0x26 // mm's SK_ANIM_FLOATING_ARMS_CROSSED
#define SK_HAND_TYPE_HOLDING_OCARINA 3     // mm's SK_HAND_TYPE_HOLDING_OCARINA

typedef struct DmStk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x9C8];
    /* 0xC4C */ DmStkActionFunc actionFunc;
    /* 0xC50 */ ColliderCylinder collider;
    /* 0xCA8 */ s16 animIndex;
    /* 0xCAA */ char unk_CAA[0x46];
    /* 0xCF0 */ u16 tatlMessageTimer;
    /* 0xCF2 */ s16 unk_CF2; // the angle it bobs by (FUN_00341e58)
    /* 0xCF4 */ char unk_CF4[0x1];
    /* 0xCF5 */ u8 handType;
    /* 0xCF6 */ char unk_CF6[0x7];
    /* 0xCFD */ u8 hasBeenHit;
} DmStk;

extern AnimationInfo sDmStkAnimationInfo[]; // 0x00669FE4, mm's sAnimationInfo

void DmStk_ChangeAnim(DmStk* self, PlayState* play, SkelAnime* skelAnime, AnimationInfo* animInfo,
                      u16 animIndex);                                                  // 0x5303BC
void DmStk_ClockTower_IdleWithOcarina(DmStk* self, PlayState* play);                   // 0x3818AC
void DmStk_ClockTower_WaitForIntroCutsceneVersion1ToEnd(DmStk* self, PlayState* play); // 0x3C02EC
void DmStk_ClockTower_WaitForIntroCutsceneVersion2ToEnd(DmStk* self, PlayState* play); // 0x384800
void FUN_0034307c(DmStk* self, PlayState* play); // 0x34307C, mm's DmStk_ClockTower_StartIntroCutsceneVersion2
void FUN_003844bc(DmStk* self, PlayState* play); // 0x3844BC, mm's DmStk_ClockTower_StartIntroCutsceneVersion1

void DmStk_ClockTower_StartDropOcarinaCutscene(DmStk* self, PlayState* play);        // 0x4457F8
void DmStk_ClockTower_WaitForDropOcarinaCutsceneToEnd(DmStk* self, PlayState* play); // 0x46E3C8
void DmStk_ClockTower_Idle(DmStk* self, PlayState* play);                            // 0x3BE310
void DmStk_StartTelescopeCutscene(DmStk* self, PlayState* play);                     // 0x381660
void DmStk_DoNothing(DmStk* self, PlayState* play);                                  // 0x2AC1B0

#ifdef __cplusplus
}
#endif

#endif
