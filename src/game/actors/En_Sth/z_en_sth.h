// A Swamp Spider House or Oceanside Spider House man. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sth/z_en_sth.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_STH_H
#define MM3D_Z_EN_STH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSth;

typedef void (*EnSthActionFunc)(struct EnSth*, PlayState*);

typedef struct EnSth {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ char unk_250[0x4];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2E0 */ char unk_2E0[0x680];
    /* 0x960 */ Vec3s headRot;
    /* 0x966 */ s16 animIndex;
    /* 0x968 */ u16 sthFlags;
    /* 0x96A */ u8 mainObjectSlot;
    /* 0x96B */ char unk_96B[0x1];
    /* 0x96C */ EnSthActionFunc actionFunc;
} EnSth;

#define STH_GET_TYPE(thisx) ((thisx)->params & 0xF)
#define STH_GET_SWAMP_BODY(thisx) ((thisx)->params & 0x100)

#define STH_FLAG_DRAW_MASK_OF_TRUTH (1 << 0)
#define STH_FLAG_OCEANSIDE_SPIDER_HOUSE_GREET (1 << 1)
#define STH_FLAG_SWAMP_SPIDER_HOUSE_SAVED (1 << 2) // set, but not read
#define STH_FLAG_DISABLE_HEAD_TRACK (1 << 3)

#define STH_ANIM_NONE -1
#define STH_ANIM_TALK 2
#define STH_ANIM_LOOK_AROUND 5
#define STH_ANIM_MAX 8

#define STH_LIMB_HEAD 9 // MM3D's numbers
#define AHG_LIMB_HEAD 14

extern u16 sSthOceanspiderhousePanicText[];              // 0x00683CC4
extern ColliderCylinderInit sEnSthCylinderInit;          // 0x00683CD8, mm's sCylinderInit
extern u16 sSthFirstOceansideSpiderHouseGreet2TextIds[]; // 0x00683CCA
extern u16 sSthFirstOceansideSpiderHouseGreet1TextIds[]; // 0x00683CD0
extern u8 sEnSthAnimations[];                            // 0x00625178, mm's sAnimations: animation indices

void FUN_0032a084(Actor* thisx, PlayState* play);                                  // 0x32A084, mm's EnSth_Destroy
void EnSth_HandlePanicConversation(EnSth* self, PlayState* play);                  // 0x3BEE88
void FUN_0058909c(EnSth* self, PlayState* play);                                   // 0x58909C, mm's EnSth_DefaultIdle
void EnSth_SwampSpiderHouseIdle(EnSth* self, PlayState* play);                     // 0x30F744
void EnSth_MoonLookingIdle(EnSth* self, PlayState* play);                          // 0x57C4F8
void EnSth_OceansideSpiderHouseIdle(EnSth* self, PlayState* play);                 // 0x2ABF18
void EnSth_HandleOceansideSpiderHouseConversation(EnSth* self, PlayState* play);   // 0x3BF1FC
void EnSth_HandleSwampSpiderHouseConversation(EnSth* self, PlayState* play);       // 0x30F454
void FUN_00310554(EnSth* self, PlayState* play);                                   // 0x310554
void EnSth_TalkAfterSwampSpiderHouseGiveMask(EnSth* self, PlayState* play);        // 0x2AC038
void EnSth_ChangeAnim(EnSth* self, s16 animIndex);                                 // 0x3EDB28
void EnSth_UpdateOceansideSpiderHouseWaitForTokens(Actor* thisx, PlayState* play); // 0x43212C
void EnSth_Update(Actor* thisx, PlayState* play);                                  // 0x3A81A4
void EnSth_Draw(Actor* thisx, PlayState* play);                                    // 0x3A80C8
s32 FUN_002f0b70(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx);         // 0x2F0B70
void FUN_002bd3c0(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);             // 0x2BD3C0

// 33 off, two words short (121 vs 123). The velocity prelude and the facing tests match. Left: the zero for the
// torso lives in r6 here and in r7 in the game, the frame is 32 bytes against the game's 28, and self is not
// kept in r6 for Actor_IsFacingPlayer.
static inline s32 EnSth_CanSpeakToPlayer(EnSth* self, PlayState* play) {
    if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play) &&
        Actor_IsFacingPlayer(&self->actor, 0x2000)) {
        return true;
    } else {
        return false;
    }
}

#ifdef __cplusplus
}
#endif

#endif
