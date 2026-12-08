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
    /* 0x0280 */ char unk_0280[0x6324];
    /* 0x65A4 */ EnJso2ActionFunc actionFunc;
    /* 0x65A8 */ char unk_65A8[0x8];
    /* 0x65B0 */ s16 action;
    /* 0x65B2 */ char unk_65B2[0x4];
    /* 0x65B6 */ s16 attackMovementTimer;
    /* 0x65B8 */ char unk_65B8[0x4];
    /* 0x65BC */ s16 timer;
    /* 0x65BE */ char unk_65BE[0xE];
    /* 0x65CC */ s16 drawDmgEffAlpha;
    /* 0x65CE */ s16 drawDmgEffType;
    /* 0x65D0 */ char unk_65D0[0x30];
    /* 0x6600 */ Vec3f bodyPartsPos[EN_JSO2_BODYPART_MAX];
    /* 0x6690 */ char unk_6690[0x4];
    /* 0x6694 */ u8 disableBlure;
    /* 0x6695 */ char unk_6695[0x7];
    /* 0x669C */ u8 isTeleporting;
    /* 0x669D */ u8 slashHitSomething;
    /* 0x669E */ char unk_669E[0x2];
    /* 0x66A0 */ f32 animEndFrame;
    /* 0x66A4 */ char unk_66A4[0x4EB0];
    /* 0xB554 */ Vec3f knockbackVelocity;
    /* 0xB560 */ char unk_B560[0x90];
    /* 0xB5F0 */ ColliderCylinder bodyCollider;
    /* 0xB648 */ ColliderQuad rightSwordCollider;
    /* 0xB6C8 */ ColliderQuad leftSwordCollider;
} EnJso2;

#define EN_JSO2_ACTION_DASH_ATTACK 6
#define EN_JSO2_ACTION_WAIT_AFTER_SLASH 9
#define EN_JSO2_ACTION_JUMP_BACK 12

#define EN_JSO2_ANIM_SLASH_LOOP 2
#define EN_JSO2_ANIM_JUMP_BACK 3
#define EN_JSO2_ANIM_LOOK_AROUND 12

#define NA_SE_EN_ANSATSUSYA_ENTRY 0x100047A  // SFX_FLAG folded in
#define NA_SE_EN_ANSATSUSYA_DASH_2 0x1000626 // SFX_FLAG folded in

void EnJso2_DashAttack(EnJso2* self, PlayState* play);       // 0x55775C
void EnJso2_SpinBeforeAttack(EnJso2* self, PlayState* play); // 0x2A7064
void EnJso2_ChangeAnim(EnJso2* self, s32 animIndex);         // 0x2F7708
void EnJso2_JumpBack(EnJso2* self, PlayState* play);         // 0x54C304
void EnJso2_Stunned(EnJso2* self, PlayState* play);          // 0x566718
void EnJso2_WaitAfterSlash(EnJso2* self, PlayState* play);   // 0x37B0A4

#ifdef __cplusplus
}
#endif

#endif
