// The Garo Master. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Jso2/z_en_jso2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_JSO2_H
#define MM3D_Z_EN_JSO2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnJso2;

typedef void (*EnJso2ActionFunc)(struct EnJso2*, PlayState*);

#define EN_JSO2_BODYPART_MAX 12

typedef struct EnJso2 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0284 */ char unk_0284[0x6320];
    /* 0x65A4 */ EnJso2ActionFunc actionFunc;
    /* 0x65A8 */ char unk_65A8[0x8];
    /* 0x65B0 */ s16 action;
    /* 0x65B2 */ s16 circlingAngle;
    /* 0x65B4 */ s16 circlingAngularVelocity;
    /* 0x65B6 */ s16 attackMovementTimer;
    /* 0x65B8 */ char unk_65B8[0x2];
    /* 0x65BA */ s16 attackTimer;
    /* 0x65BC */ s16 timer;
    /* 0x65BE */ char unk_65BE[0x2];
    /* 0x65C0 */ f32 subCamMaxVelocityFrac;
    /* 0x65C4 */ f32 subCamVelocity;
    /* 0x65C8 */ s32 type;
    /* 0x65CC */ s16 drawDmgEffAlpha;
    /* 0x65CE */ s16 drawDmgEffType;
    /* 0x65D0 */ char unk_65D0[0x10];
    /* 0x65E0 */ s32 isFadingAway;
    /* 0x65E4 */ char unk_65E4[0xC];
    /* 0x65F0 */ Vec3f bombPos;
    /* 0x65FC */ Actor* bomb;
    /* 0x6600 */ Vec3f bodyPartsPos[EN_JSO2_BODYPART_MAX];
    /* 0x6690 */ char unk_6690[0x2];
    /* 0x6692 */ s16 alpha;
    /* 0x6694 */ u8 disableBlure;
    /* 0x6695 */ char unk_6695[0x7];
    /* 0x669C */ u8 isTeleporting;
    /* 0x669D */ u8 slashHitSomething;
    /* 0x669E */ char unk_669E[0x2];
    /* 0x66A0 */ f32 animEndFrame;
    /* 0x66A4 */ f32 scale;
    /* 0x66A8 */ char unk_66A8[0x4EAC];
    /* 0xB554 */ Vec3f knockbackVelocity;
    /* 0xB560 */ char unk_B560[0x90];
    /* 0xB5F0 */ ColliderCylinder bodyCollider;
    /* 0xB648 */ ColliderQuad rightSwordCollider;
    /* 0xB6C8 */ ColliderQuad leftSwordCollider;
    /* 0xB748 */ s32 animIndex;
    /* 0xB74C */ s16 cutsceneTimer;
    /* 0xB74E */ s16 cutsceneState; // mm's union with appearState
    /* 0xB750 */ s16 subCamId;
    /* 0xB752 */ s16 blowUpFrameCounter;
    /* 0xB754 */ f32 subCamFov;
    /* 0xB758 */ f32 subCamFovNext;
    /* 0xB75C */ Vec3f subCamEye;
    /* 0xB768 */ Vec3f subCamAt;
    /* 0xB774 */ char unk_B774[0xC];
    /* 0xB780 */ Vec3f subCamEyeNext;
    /* 0xB78C */ Vec3f subCamAtNext;
} EnJso2;

#define EN_JSO2_ACTION_CIRCLE_PLAYER 3
#define EN_JSO2_ACTION_SPIN_BEFORE_ATTACK 5
#define EN_JSO2_ACTION_DASH_ATTACK 6
#define EN_JSO2_ACTION_SLASH 7
#define EN_JSO2_ACTION_SPIN_ATTACK 8
#define EN_JSO2_ACTION_WAIT_AFTER_SLASH 9
#define EN_JSO2_ACTION_JUMP_BACK 12
#define EN_JSO2_ACTION_BLOW_UP 14
#define EN_JSO2_ACTION_FALL_FROM_TELEPORT 16

#define EN_JSO2_ANIM_BOUNCE 8
#define EN_JSO2_ANIM_DASH_ATTACK 0
#define EN_JSO2_ANIM_SLASH_START 1
#define EN_JSO2_ANIM_SLASH_LOOP 2
#define EN_JSO2_ANIM_JUMP_BACK 3
#define EN_JSO2_ANIM_LOOK_AROUND 12
#define EN_JSO2_ANIM_SPIN_ATTACK 14
#define EN_JSO2_COLLAPSE 19      // mm's name
#define EN_JSO2_TREMBLE 20       // mm's name
#define EN_JSO2_TAKE_OUT_BOMB 21 // mm's name
#define EN_JSO2_HOLD_BOMB 22     // MM3D's: the bomb is held for 15 frames before it is lit

#define EN_COL_MAN_GAMEPLAY_BOMB 4

#define EN_JSO2_TYPE_LIGHT_ARROW_ROOM 0

#define EN_JSO2_DEATH_CS_STATE_STARTED 0

#define NA_SE_EN_ANSATSUSYA_FALL 0x100062C // SFX_FLAG folded in

void EnJso2_FadeAway(EnJso2* self, PlayState* play);          // 0x335C94
void EnJso2_DashAttack(EnJso2* self, PlayState* play);        // 0x55775C
void EnJso2_SpinBeforeAttack(EnJso2* self, PlayState* play);  // 0x2A7064
void EnJso2_ChangeAnim(EnJso2* self, s32 animIndex);          // 0x2F7708
void EnJso2_JumpBack(EnJso2* self, PlayState* play);          // 0x54C304
void EnJso2_Stunned(EnJso2* self, PlayState* play);           // 0x566718
void EnJso2_WaitAfterSlash(EnJso2* self, PlayState* play);    // 0x37B0A4
void EnJso2_SetupCirclePlayer(EnJso2* self, PlayState* play); // 0x30CDC8
void EnJso2_CirclePlayer(EnJso2* self, PlayState* play);      // 0x574DA0
void EnJso2_Teleport(EnJso2* self, PlayState* play);          // 0x2A5B94
void EnJso2_FallFromTeleport(EnJso2* self, PlayState* play);  // 0x2C2950
void EnJso2_Slash(EnJso2* self, PlayState* play);             // 0x276078
void EnJso2_SpinAttack(EnJso2* self, PlayState* play);        // 0x37EE00
void EnJso2_Damaged(EnJso2* self, PlayState* play);           // 0x27AD18
void EnJso2_Dead(EnJso2* self, PlayState* play);              // 0x37C4FC
void EnJso2_DeathCutscene(EnJso2* self, PlayState* play);     // 0x2F8A50
void EnJso2_BlowUp(EnJso2* self, PlayState* play);            // 0x551F3C

static inline void EnJso2_SetupJumpBack(EnJso2* self) {
    EnJso2_ChangeAnim(self, EN_JSO2_ANIM_JUMP_BACK);
    self->actor.speed = 7.0f;
    self->actor.velocity.y = 20.0f;
    self->actor.world.rot.y = -self->actor.world.rot.y;
    self->isTeleporting = false;
    self->action = EN_JSO2_ACTION_JUMP_BACK;
    self->actionFunc = EnJso2_JumpBack;
}

#ifdef __cplusplus
}
#endif

#endif
