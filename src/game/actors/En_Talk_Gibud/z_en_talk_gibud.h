// The Gibdos of Ikana Canyon's well who ask for an item. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Talk_Gibud/z_en_talk_gibud.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TALK_GIBUD_H
#define MM3D_Z_EN_TALK_GIBUD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTalkGibud;

typedef void (*EnTalkGibudActionFunc)(struct EnTalkGibud*, PlayState*);

// MM3D's offsets.
typedef struct EnTalkGibud {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ EnTalkGibudActionFunc actionFunc;
    /* 0x2E0 */ char unk_2E0[0xC0];
    /* 0x3A0 */ s32 switchFlag; // mm's name
    /* 0x3A4 */ char unk_3A4[0x6F6];
    /* 0xA9A */ Vec3s headRot;
    /* 0xAA0 */ Vec3s torsoRot;
    /* 0xAA6 */ union {
        s16 headShakeTimer;     // mm's name
        s16 disappearanceTimer; // mm's name
        s16 stunTimer;          // mm's name
        s16 deathTimer;         // mm's name
    };
    /* 0xAA8 */ char unk_AA8[0xB];
    /* 0xAB3 */ s8 unk_3F7; // mm's
} EnTalkGibud;

#define EN_TALK_GIBUD_ANIM_DEATH 6
#define EN_TALK_GIBUD_ANIM_IDLE 9
#define EN_TALK_GIBUD_ANIM_WALK 10

extern AnimationInfo sEnTalkGibudAnimationInfo[]; // 0x00684F90, mm's sAnimationInfo

void EnTalkGibud_TurnAwayAndShakeHead(EnTalkGibud* self, PlayState* play); // 0x3D5CF8
void EnTalkGibud_AttemptPlayerFreeze(EnTalkGibud* self, PlayState* play);  // 0x3D5B2C
void EnTalkGibud_Disappear(EnTalkGibud* self, PlayState* play);            // 0x4329F4
void EnTalkGibud_WalkToPlayer(EnTalkGibud* self, PlayState* play);         // 0x4BCAD4
void EnTalkGibud_WalkToHome(EnTalkGibud* self, PlayState* play);           // 0x45F6D0
void EnTalkGibud_Dead(EnTalkGibud* self, PlayState* play);                 // 0x3D5904
void EnTalkGibud_Stunned(EnTalkGibud* self, PlayState* play);              // 0x483210
// mm's EnTalkGibud_GrabFail; the game has two copies of its code (FUN_0045d990, EnRailgibud's).
void FUN_00483338(EnTalkGibud* self, PlayState* play); // 0x483338

static void EnTalkGibud_SetupWalkToPlayer(EnTalkGibud* self) {
    self->skelAnime.unk_89 = 0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnTalkGibudAnimationInfo, EN_TALK_GIBUD_ANIM_WALK);
    self->actor.speed = 0.4f;

    if (self->actionFunc == EnTalkGibud_AttemptPlayerFreeze) {
        self->headShakeTimer = 120;
    } else {
        self->headShakeTimer = 30;
    }

    self->actionFunc = EnTalkGibud_WalkToPlayer;
}

#ifdef __cplusplus
}
#endif

#endif
