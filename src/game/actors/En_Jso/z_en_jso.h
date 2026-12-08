// The Garo. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Jso/z_en_jso.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_JSO_H
#define MM3D_Z_EN_JSO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnJso;

typedef void (*EnJsoActionFunc)(struct EnJso*, PlayState*);

#define EN_JSO_BODYPART_MAX 12

typedef struct EnJso {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0280 */ char unk_0280[0x12FC];
    /* 0x157C */ EnJsoActionFunc actionFunc;
    /* 0x1580 */ s16 action;
    /* 0x1582 */ s16 circlingAngle;
    /* 0x1584 */ s16 circlingAngularVelocity;
    /* 0x1586 */ s16 attackMovementTimer;
    /* 0x1588 */ char unk_1588[0x2];
    /* 0x158A */ s16 attackTimer;
    /* 0x158C */ s16 timer;
    /* 0x158E */ char unk_158E[0x2];
    /* 0x1590 */ s16 isPlayerLockedOn;
    /* 0x1592 */ s16 isAttacking;
    /* 0x1594 */ char unk_1594[0x18];
    /* 0x15AC */ s16 drawDmgEffAlpha;
    /* 0x15AE */ s16 drawDmgEffType;
    /* 0x15B0 */ char unk_15B0[0x8];
    /* 0x15B8 */ Vec3f bodyPartsPos[EN_JSO_BODYPART_MAX];
    /* 0x1648 */ char unk_1648[0x4];
    /* 0x164C */ s16 textIndex;
    /* 0x164E */ char unk_164E[0x2];
    /* 0x1650 */ u8 disableBlure;
    /* 0x1651 */ u8 swordState;
    /* 0x1652 */ u8 slashHitSomething;
    /* 0x1653 */ char unk_1653[0x1];
    /* 0x1654 */ f32 animEndFrame;
    /* 0x1658 */ char unk_1658[0x8];
    /* 0x1660 */ ColliderCylinder bodyCollider;
    /* 0x16B8 */ ColliderQuad rightSwordCollider;
    /* 0x1738 */ ColliderQuad leftSwordCollider;
    /* 0x17B8 */ char unk_17B8[0xC];
    /* 0x17C4 */ s32 afterimageCount;
    /* 0x17C8 */ char unk_17C8[0x9C30];
    /* 0xB3F8 */ Vec3f knockbackVelocity;
} EnJso;

#define EN_JSO_ACTION_INTRO_CUTSCENE 0
#define EN_JSO_ACTION_REAPPEAR 1
#define EN_JSO_ACTION_CIRCLE_PLAYER 2
#define EN_JSO_ACTION_SPIN_BEFORE_ATTACK 4
#define EN_JSO_ACTION_DASH_ATTACK 5
#define EN_JSO_ACTION_WAIT_AFTER_SLASH 7
#define EN_JSO_ACTION_KNOCKED_BACK 9
#define EN_JSO_ACTION_JUMP_BACK 12
#define EN_JSO_ACTION_FALL_DOWN_AND_TALK 14

#define EN_JSO_ANIM_APPEAR 0
#define EN_JSO_ANIM_BOUNCE 2
#define EN_JSO_ANIM_DASH_ATTACK 4
#define EN_JSO_ANIM_SLASH_LOOP 6
#define EN_JSO_ANIM_KNOCKED_BACK 7
#define EN_JSO_ANIM_JUMP_BACK 10
#define EN_JSO_ANIM_FALL_DOWN 11

#define EN_JSO_SWORD_STATE_BOTH_DRAWN 0
#define EN_JSO_SWORD_STATE_KNOCKED_OUT_OF_HANDS 1

#define NA_SE_EN_ANSATSUSYA_ENTRY 0x100047A  // SFX_FLAG folded in
#define NA_SE_EN_ANSATSUSYA_DASH_2 0x1000626 // SFX_FLAG folded in
#define NA_SE_EN_ANSATSUSYA_MOVING 0x1000625 // SFX_FLAG folded in
#define NA_SE_EN_ANSATSUSYA_CRYING 0x1000628 // SFX_FLAG folded in
#define NA_SE_EN_ANSATSUSYA_SKIP 0x1000629   // SFX_FLAG folded in
#define NA_SE_EN_ANSATSUSYA_SWORD 0x100062F  // SFX_FLAG folded in

void EnJso_DashAttack(EnJso* self, PlayState* play);        // 0x557520
void EnJso_SpinBeforeAttack(EnJso* self, PlayState* play);  // 0x2A6F88
void EnJso_ChangeAnim(EnJso* self, s32 animIndex);          // 0x2F7588
void EnJso_SetupReappear(EnJso* self, PlayState* play);     // 0x37E91C
void EnJso_Reappear(EnJso* self, PlayState* play);          // 0x27E258
void EnJso_SetupCirclePlayer(EnJso* self, PlayState* play); // 0x30CD10
void EnJso_CirclePlayer(EnJso* self, PlayState* play);      // 0x5745C4
void EnJso_WaitAfterSlash(EnJso* self, PlayState* play);    // 0x37B034
void EnJso_KnockedBack(EnJso* self, PlayState* play);       // 0x3BD19C
void EnJso_SetupJumpBack(EnJso* self);                      // 0x2F7BB8
void EnJso_JumpBack(EnJso* self, PlayState* play);          // 0x54C1F8
void EnJso_FallDownAndTalk(EnJso* self, PlayState* play);   // 0x30A5AC

#ifdef __cplusplus
}
#endif

#endif
