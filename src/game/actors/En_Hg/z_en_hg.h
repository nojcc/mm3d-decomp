// Pamela's father, the Gibdo man actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hg/z_en_hg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HG_H
#define MM3D_Z_EN_HG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHg;

typedef void (*EnHgActionFunc)(struct EnHg*, PlayState*);

#define PAMELAS_FATHER_GIBDO_LIMB_MAX 18

typedef struct EnHg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x4];
    /* 0x2E0 */ EnHgActionFunc actionFunc;
    /* 0x2E4 */ char unk_2E4[0x30];
    /* 0x314 */ s32 csIdIndex;
    /* 0x318 */ s32 animIndex;
    /* 0x31C */ SkelJoint jointTable[18];
    /* 0x6C4 */ SkelJoint morphTable[18];
    /* 0xA6C */ char unk_A6C[0xC];
    /* 0xA78 */ u16 csIdList[4];
    /* 0xA80 */ u8 unk_A80; // set when the Song of Healing is played out of human form
} EnHg;

typedef enum EnHgCsIndex {
    /* 0 */ HG_CS_FIRST_ENCOUNTER,
    /* 1 */ HG_CS_GET_MASK,
    /* 2 */ HG_CS_SUBSEQUENT_ENCOUNTER,
    /* 3 */ HG_CS_SONG_OF_HEALING
} EnHgCsIndex;

typedef enum EnHgAnimation {
    /* 0 */ HG_ANIM_IDLE,
    /* 1 */ HG_ANIM_LURCH_FORWARD,
    /* 2 */ HG_ANIM_RECOIL,
    /* 3 */ HG_ANIM_LEAN_FORWARD,
    /* 4 */ HG_ANIM_REACH_FORWARD,
    /* 5 */ HG_ANIM_CURL_UP,
    /* 6 */ HG_ANIM_CROUCHED_PANIC,
    /* 7 */ HG_ANIM_PANIC,
    /* 8 */ HG_ANIM_MAX
} EnHgAnimation;

#define CS_CMD_ACTOR_CUE_484 484
#define NA_SE_EN_HALF_REDEAD_TRANS 0x1000723           // MM3D's id
#define NA_SE_EN_HALF_REDEAD_SURPRISE 0x1000721        // MM3D's id
#define NA_SE_EN_HALF_REDEAD_LOOP_FLAGGED 0x1000720    // MM3D's NA_SE_EN_HALF_REDEAD_LOOP - SFX_FLAG
#define NA_SE_EN_HALF_REDEAD_SCREAME_FLAGGED 0x1000722 // MM3D's NA_SE_EN_HALF_REDEAD_SCREAME - SFX_FLAG

extern AnimationInfo sEnHgAnimationInfo[]; // 0x00678A38, mm's sAnimationInfo

void EnHg_ChasePlayerWait(EnHg* self, PlayState* play); // 0x243F7C
void EnHg_Wait(EnHg* self, PlayState* play);            // 0x243FC0
void EnHg_HandleCutscene(EnHg* self, PlayState* play);  // 0x243CAC
void EnHg_PlayCutscene(EnHg* self, PlayState* play);    // 0x35CE68

void EnHg_SetupChasePlayer(EnHg* self);             // 0x45A06C
void EnHg_ChasePlayer(EnHg* self, PlayState* play); // 0x35CD58
void FUN_002df7c0(Actor* thisx, PlayState* play);   // 0x2DF7C0, mm's EnHg_Destroy
void FUN_0029839c(EnHg* self, PlayState* play);     // 0x29839C, as mm's EnHg_ReactToHit

static inline void EnHg_SetupWait(EnHg* self) {
    FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, HG_ANIM_IDLE);
    self->actionFunc = EnHg_Wait;
}

#ifdef __cplusplus
}
#endif

#endif
