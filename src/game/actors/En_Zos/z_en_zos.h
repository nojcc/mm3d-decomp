// Evan, the Indigo-Go's keyboardist. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Zos/z_en_zos.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ZOS_H
#define MM3D_Z_EN_ZOS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZos;

typedef void (*EnZosActionFunc)(struct EnZos*, PlayState*);

typedef enum EnZosAnimation {
    /* -1 */ EN_ZOS_ANIM_NONE = -1,
    /*  0 */ EN_ZOS_ANIM_LEAN_ON_KEYBOARD,
    /*  1 */ EN_ZOS_ANIM_LEAN_ON_KEYBOARD_AND_SIGH,
    /*  2 */ EN_ZOS_ANIM_HANDS_ON_HIPS,
    /*  3 */ EN_ZOS_ANIM_TALK_FOOT_TAP,
    /*  4 */ EN_ZOS_ANIM_TALK_LOOK_DOWN,
    /*  5 */ EN_ZOS_ANIM_TALK_ARMS_OUT,
    /*  6 */ EN_ZOS_ANIM_TALK_HANDS_ON_HIPS,
    /*  7 */ EN_ZOS_ANIM_PLAY_RIGHT,
    /*  8 */ EN_ZOS_ANIM_PLAY_LEFT,
    /*  9 */ EN_ZOS_ANIM_INSPIRED,
    /* 10 */ EN_ZOS_ANIM_SLOW_PLAY,
    /* 11 */ EN_ZOS_ANIM_PLAY_RIGHT_SHORTENED,
    /* 12 */ EN_ZOS_ANIM_PLAY_LEFT_SHORTENED,
    /* 13 */ EN_ZOS_ANIM_MAX
} EnZosAnimation;

#define EVAN_LIMB_MAX 17 // mm's
#define ENZOS_GET_F(thisx) ((thisx)->params & 0xF)
#define ENZOS_F_1 1
#define ENZOS_F_2 2

typedef struct EnZos {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ZARInfo* zarInfo;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ SkelJoint jointTable[EVAN_LIMB_MAX];
    /* 0x5FC */ SkelJoint morphTable[EVAN_LIMB_MAX];
    /* 0x970 */ char faceAnims[0x1F0]; // SkelAnime_SetFaceAnimations
    /* 0xB60 */ void* model;           // FUN_001fd6f4 makes it
    /* 0xB64 */ ColliderCylinder collider;
    /* 0xBBC */ s16 eyeIndex;
    /* 0xBBE */ s16 blinkTimer;
    /* 0xBC0 */ char unk_BC0[0x6];
    /* 0xBC6 */ u16 unk_2B6;
    /* 0xBC8 */ s16 animIndex;
    /* 0xBCA */ s16 cueId;
    /* 0xBCC */ s16 unk_2BC; // mm's name
    /* 0xBCE */ char unk_BCE[0x2];
    /* 0xBD0 */ EnZosActionFunc actionFunc;
} EnZos;

extern ColliderCylinderInit sEnZosCylinderInit; // 0x006879F8, mm's sCylinderInit

void EnZos_Init(Actor* thisx, PlayState* play);   // 0x32BF18
void FUN_0051986c(EnZos* self, PlayState* play);  // 0x51986C, where mm sets func_80BBC24C
void func_80BBB8AC(EnZos* self, PlayState* play); // 0x282384
void func_80BBB718(EnZos* self, PlayState* play); // 0x2AA984
void func_80BBBDE0(EnZos* self, PlayState* play); // 0x519204
// mm's EnZos_ChangeAnim(this, animIndex, animMode) with two more arguments in MM3D: whether to skip the animation
// already playing, and the morph frames (mm's -5.0f).
void EnZos_ChangeAnim(EnZos* self, s16 animIndex, u8 animMode, s32 skipIfPlaying, f32 morphFrames); // 0x3EDD14
void func_80BBC14C(EnZos* self, PlayState* play);                                                   // 0x5195F4
void func_80BBC070(EnZos* self, PlayState* play);                                                   // 0x282B58
void FUN_003306a0(EnZos* self, PlayState* play);  // 0x3306A0, mm's func_80BBC22C
s32 func_80BBAFFC(EnZos* self, PlayState* play);  // 0x3306A4
void func_80BBC298(EnZos* self, PlayState* play); // 0x259498
void func_80BBC37C(EnZos* self, PlayState* play); // 0x576AD4
void func_80BBB4CC(EnZos* self, PlayState* play); // 0x282190
void func_80BBB354(EnZos* self, PlayState* play); // 0x2822B8
void func_80BBB2C4(EnZos* self, PlayState* play); // 0x5756C0
void func_80BBB574(EnZos* self, PlayState* play); // 0x2AAC08
void func_80BBBB84(EnZos* self, PlayState* play); // 0x2CB2A0

#define WEEKEVENTREG_RECEIVED_EVAN_HEART_PIECE PACK_WEEKEVENTREG_FLAG(39, 0x20)
#define WEEKEVENTREG_41_10 PACK_WEEKEVENTREG_FLAG(41, 0x10)
#define WEEKEVENTREG_78_01 PACK_WEEKEVENTREG_FLAG(78, 0x01)

#ifdef __cplusplus
}
#endif

#endif
