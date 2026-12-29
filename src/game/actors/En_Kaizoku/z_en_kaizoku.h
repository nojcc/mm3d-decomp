// The Gerudo pirate fighter. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.h, as far as it is used. mm's PictoActor is the actor here; MM3D's
// fields sit 0xB28 bytes after mm's.
#ifndef MM3D_Z_EN_KAIZOKU_H
#define MM3D_Z_EN_KAIZOKU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define KAIZOKU_BODYPART_MAX 15

struct EnKaizoku;

typedef void (*EnKaizokuActionFunc)(struct EnKaizoku*, PlayState*);

typedef struct EnKaizoku {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ char unk_28C[0x958];
    /* 0xBE4 */ FaceAnimations faceAnims;
    /* 0xDD4 */ EnKaizokuActionFunc actionFunc;
    /* 0xDD8 */ s16 action; // KAIZOKU_ACTION_*
    /* 0xDDA */ s16 combatTimer;
    /* 0xDDC */ s16 lookTimer;
    /* 0xDDE */ s16 iceTimer;
    /* 0xDE0 */ s16 drawDmgEffTimer;
    /* 0xDE2 */ s16 drawDmgEffType;
    /* 0xDE4 */ char unk_DE4[0x4];
    /* 0xDE8 */ f32 drawDmgEffScale;            // mm's
    /* 0xDEC */ f32 drawDmgEffFrozenSteamScale; // mm's
    /* 0xDF0 */ s16 textIdOffset;
    /* 0xDF2 */ s16 textType;
    /* 0xDF4 */ s16 eyeIndex; // mm's
    /* 0xDF6 */ char unk_DF6[0x2];
    /* 0xDF8 */ s16 spinAttackState;
    /* 0xDFA */ s16 swordState;
    /* 0xDFC */ s16 exitIndex;
    /* 0xDFE */ s16 csId;
    /* 0xE00 */ u8 animationsDisabled;
    /* 0xE01 */ char unk_E01[0x3];
    /* 0xE04 */ f32 animEndFrame;
    /* 0xE08 */ f32 circlingRate;
    /* 0xE0C */ char unk_E0C[0x8];
    /* 0xE14 */ s32 unk_E14; // an index of D_0067B528
    /* 0xE18 */ char unk_E18[0x20];
    /* 0xE38 */ Vec3f bodyPartsPos[KAIZOKU_BODYPART_MAX];
    /* 0xEEC */ Vec3f velocity;
    /* 0xEF8 */ s32 blureIndex;
    /* 0xEFC */ ColliderCylinder bodyCollider; // MM3D's cylinder is 0xC bytes larger, so what follows is 0xC later
    /* 0xF54 */ ColliderQuad swordCollider;
    /* 0xFD4 */ char unk_FD4[0xE0];
    /* 0x10B4 */ Vec3f rightFootPos;
    /* 0x10C0 */ Vec3f leftFootPos;
    /* 0x10CC */ s32 cutsceneTimer;
    /* 0x10D0 */ s16 cutsceneState;
    /* 0x10D2 */ s16 subCamId;
    /* 0x10D4 */ char unk_10D4[0x4];
    /* 0x10D8 */ Vec3f subCamEye;
    /* 0x10E4 */ Vec3f subCamAt;
    /* 0x10F0 */ Vec3f subCamUp;
} EnKaizoku;

void EnKaizoku_Stunned(EnKaizoku* self, PlayState* play);                // 0x2C6E60
void EnKaizoku_SetupReady(EnKaizoku* self);                              // 0x30B2DC
void EnKaizoku_SetupRollBack(EnKaizoku* self);                           // 0x4135E0
void EnKaizoku_SetupBlock(EnKaizoku* self);                              // 0x3BB9E4
void EnKaizoku_SetupCircle(EnKaizoku* self);                             // 0x4FF91C
void EnKaizoku_Advance(EnKaizoku* self, PlayState* play);                // 0x2A5EF0
void EnKaizoku_Pivot(EnKaizoku* self, PlayState* play);                  // 0x33B744
void EnKaizoku_Circle(EnKaizoku* self, PlayState* play);                 // 0x30AEFC
void EnKaizoku_SetupSpinDodge(EnKaizoku* self, PlayState* play);         // 0x2C2C1C
void EnKaizoku_RollBack(EnKaizoku* self, PlayState* play);               // 0x2F7C38
void EnKaizoku_Jump(EnKaizoku* self, PlayState* play);                   // 0x2FE07C
void EnKaizoku_SetupJump(EnKaizoku* self);                               // 0x414310
void EnKaizoku_SetupSlash(EnKaizoku* self);                              // 0x2FF6E8
s32 EnKaizoku_ReactToPlayer(EnKaizoku* self, PlayState* play, s16 arg2); // 0x3B6BCC
s32 EnKaizoku_DodgeRanged(EnKaizoku* self, PlayState* play);             // 0x52F978
void EnKaizoku_Block(EnKaizoku* self, PlayState* play);                  // 0x2A47A0
void EnKaizoku_Slash(EnKaizoku* self, PlayState* play);

#define KAIZOKU_ACTION_HIDDEN 0
#define KAIZOKU_ACTION_READY 1
#define KAIZOKU_ACTION_SPIN_DODGE 2
#define KAIZOKU_ACTION_CIRCLE 3
#define KAIZOKU_ACTION_ADVANCE 4
#define KAIZOKU_ACTION_ROLL_FORWARD 5
#define KAIZOKU_ACTION_JUMP 6
#define KAIZOKU_ACTION_BLOCK 12
#define KAIZOKU_ACTION_ROLL_BACK 7
#define KAIZOKU_ACTION_SLASH 9
#define KAIZOKU_ACTION_SPIN_ATTACK 11
#define KAIZOKU_ACTION_STUNNED 13
#define KAIZOKU_ACTION_KNOCK_DOWN 15
#define KAIZOKU_ACTION_SCENE_FADE 16

#define KAIZOKU_ANIM_BLOCK 7
#define KAIZOKU_ANIM_FLIP 8
#define KAIZOKU_ANIM_SLASH_ATTCK 9 // the spelling is mm's
#define KAIZOKU_ANIM_SPIN_ATTACK 10
#define KAIZOKU_ANIM_LOWER_WEAPONS 14
#define KAIZOKU_ANIM_15 15 // MM3D's; mm has no animation between the lowered weapons and the sword swing here
#define KAIZOKU_ANIM_DEFEAT 16
#define KAIZOKU_ANIM_DEMONSTRATIVE_SWORD_SWING 19

#define KAIZOKU_TALK_PLAYER_DEFEAT 3

#define NA_SE_EN_LAST2_SHOUT 0x1000621   // SFX_FLAG folded in
#define NA_SE_EN_PIRATE_BREATH 0x100061F // SFX_FLAG folded in
#define NA_SE_EN_PIRATE_DEAD 0x1000602
#define NA_SE_EN_GERUDOFT_WALK 0x1000608

extern Color_RGBA8 D_0067B528[];
void FUN_004295c4(void);
void FUN_00429738(void* arg0, s32 limbIndex, MtxF* mtx, Actor* actor);
extern u16 sKaizokuTextIds[]; // 0x0067B2D4

void EnKaizoku_ChangeAnim(EnKaizoku* self, s32 animIndex);        // 0x2F6234
void EnKaizoku_DefeatKnockdown(EnKaizoku* self, PlayState* play); // 0x54D764
void EnKaizoku_PlayerLoss(EnKaizoku* self, PlayState* play);      // 0x2C6A14
void EnKaizoku_SpinAttack(EnKaizoku* self, PlayState* play);      // 0x37D658

#define KAIZOKU_ANIM_WALK 4
#define KAIZOKU_ANIM_SIDESTEP 3
#define KAIZOKU_ANIM_FIGHTING_IDLE 0

void EnKaizoku_Ready(EnKaizoku* self, PlayState* play);       // 0x56AFB0
void EnKaizoku_SpinDodge(EnKaizoku* self, PlayState* play);   // 0x53ADAC
void EnKaizoku_RollForward(EnKaizoku* self, PlayState* play); // 0x2A7CEC

static void EnKaizoku_SetupSlashInline(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_SLASH_ATTCK);
    self->swordCollider.base.atFlags &= ~AT_BOUNCED;
    self->actor.speed = 0.0f;
    self->spinAttackState = 0;
    AudioSfx_StopByPosAndId(&self->actor.world.pos, NA_SE_EN_PIRATE_BREATH);
    self->action = KAIZOKU_ACTION_SLASH;
    self->actionFunc = EnKaizoku_Slash;
}

static void EnKaizoku_SetupSpinAttack(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_SPIN_ATTACK);
    self->swordCollider.base.atFlags &= ~(AT_BOUNCED | AT_HIT);
    self->actor.speed = 0.0f;
    self->spinAttackState = 0;
    self->action = KAIZOKU_ACTION_SPIN_ATTACK;
    self->actionFunc = EnKaizoku_SpinAttack;
}

#ifdef __cplusplus
}
#endif

#endif
