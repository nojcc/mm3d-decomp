// A ReDead or Gibdo. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Rd/z_en_rd.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RD_H
#define MM3D_Z_EN_RD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRd;

typedef void (*EnRdActionFunc)(struct EnRd*, PlayState*);

typedef struct EnRd {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ EnRdActionFunc actionFunc;
    /* 0x288 */ char unk_288[0x804];
    /* 0xA8C */ s16 headShakeTimer;
    /* 0xA8E */ union {
        s16 animationJudderTimer;
        s16 stunTimer;
        s16 deathTimer;
        s16 coffinRiseForwardAccelTimer;
    };
    /* 0xA90 */ s16 headRotY;
    /* 0xA92 */ s16 torsoRotY;
    /* 0xA94 */ s16 flags;
    /* 0xA96 */ s16 alpha;
    /* 0xA98 */ s16 sunsSongStunTimer;
    /* 0xA9A */ char unk_A9A[0x2];
    /* 0xA9C */ union {
        s16 danceEndTimer;
        s16 pirouetteAngularVelocity;
    };
    /* 0xA9E */ char unk_A9E[0x3];
    /* 0xAA1 */ u8 stunnedBySunsSong;
    /* 0xAA2 */ char unk_AA2[0x3];
    /* 0xAA5 */ u8 isMourning;
    /* 0xAA6 */ char unk_AA6[0x2];
    /* 0xAA8 */ u8 action;
    /* 0xAA9 */ u8 damageEffect;
    /* 0xAAA */ s8 unk_3F1; // mm's name; related to player->unk_ADD
} EnRd;

#define EN_RD_ACTION_IDLE 0
#define EN_RD_ACTION_STUNNED 1
#define EN_RD_ACTION_WALKING_TO_HOME 2
#define EN_RD_ACTION_WALKING_TO_PLAYER_OR_RELEASING_GRAB 4
#define EN_RD_ACTION_STANDING_UP 5
#define EN_RD_ACTION_CROUCHING 6
#define EN_RD_ACTION_ATTEMPTING_PLAYER_STUN 7
#define EN_RD_ACTION_TURNING_AWAY_AND_SHAKING_HEAD 9
#define EN_RD_ACTION_CLAPPING_DANCE 15

#define EN_RD_FLAG_CANNOT_FREEZE_PLAYER 0x80

#define EN_RD_GET_TYPE(thisx) ((thisx)->params)
#define EN_RD_GET_SWITCH_FLAG(this) ((this)->flags & 0x7F)

#define EN_RD_TYPE_GIBDO (-2)
#define EN_RD_TYPE_DOES_NOT_MOURN_IF_WALKING 0
#define EN_RD_TYPE_CRYING 2

// MM3D's animations, as indices in the skeleton's list.
#define EN_RD_ANIM_LOOK_BACK 8
#define EN_RD_ANIM_SOBBING 9
#define EN_RD_ANIM_STAND_UP 13
#define EN_RD_ANIM_IDLE 14
#define EN_RD_ANIM_WALK 15

#define EN_RD_DMGEFF_STUN 1
#define EN_RD_DMGEFF_ZORA_MAGIC 12

#define NA_SE_EN_LIGHT_ARROW_HIT 0x100049E

void FUN_002e6f40(EnRd* self, PlayState* play);                                      // 0x2E6F40, mm's EnRd_Crouch
void EnRd_AttemptPlayerFreeze(EnRd* self, PlayState* play);                          // 0x328AC4
void EnRd_TurnAwayAndShakeHead(EnRd* self, PlayState* play);                         // 0x328BAC
void EnRd_GrabFail(EnRd* self, PlayState* play);                                     // 0x401894
void EnRd_WalkToHome(EnRd* self, PlayState* play);                                   // 0x3A66D8
void EnRd_Idle(EnRd* self, PlayState* play);                                         // 0x328CB4
void EnRd_WalkToPlayer(EnRd* self, PlayState* play);                                 // 0x3D44C0
void FUN_003656d0(EnRd* self, PlayState* play);                                      // 0x3656D0
void EnRd_WalkToParent(EnRd* self, PlayState* play);                                 // 0x4013C4
void EnRd_Stunned(EnRd* self, PlayState* play);                                      // 0x4015B4
void EnRd_SetupIdle(EnRd* self);                                                     // 0x430F64
void EnRd_EndPirouetteWhenPlayerIsClose(EnRd* self, PlayState* play);                // 0x45DB18
void EnRd_EndClappingOrSquattingDanceWhenPlayerIsClose(EnRd* self, PlayState* play); // 0x4A4688
void EnRd_StandUp(EnRd* self, PlayState* play);                                      // 0x36587C
void EnRd_Pirouette(EnRd* self, PlayState* play);

static inline void EnRd_SetupAttemptPlayerFreeze(EnRd* self) {
    self->action = EN_RD_ACTION_ATTEMPTING_PLAYER_STUN;
    self->actionFunc = EnRd_AttemptPlayerFreeze;
}

static inline void EnRd_SetupStandUp(EnRd* self) {
    self->skelAnime.unk_89 = 0;
    FUN_00515538(&self->skelAnime, (struct AnimationHeader*)EN_RD_ANIM_STAND_UP, -4.0f);
    self->action = EN_RD_ACTION_STANDING_UP;
    self->actionFunc = EnRd_StandUp;
}

#ifdef __cplusplus
}
#endif

#endif
