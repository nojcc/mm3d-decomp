// The Postman's counting game. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mm3/z_en_mm3.h, as far as it is used; its fields 0x850 later than mm's.
#ifndef MM3D_Z_EN_MM3_H
#define MM3D_Z_EN_MM3_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMm3;

typedef void (*EnMm3ActionFunc)(struct EnMm3*, PlayState*);

#define OBJECT_MM_LIMB_MAX 15

typedef struct EnMm3 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ char faceAnims[0x1F0]; // MM3D's: set up by SkelAnime_SetFaceAnimations from skelAnime
    /* 0x474 */ ColliderCylinder collider;
    /* 0x4CC */ EnMm3ActionFunc actionFunc;
    /* 0x4D0 */ char unk_4D0[0x4];
    /* 0x4D4 */ s32 unk_1DC; // mm's names, after their offsets there
    /* 0x4D8 */ SkelJoint jointTable[OBJECT_MM_LIMB_MAX];
    /* 0x7E4 */ SkelJoint morphTable[OBJECT_MM_LIMB_MAX];
    /* 0xAF0 */ Vec3s headRot;
    /* 0xAF6 */ Vec3s torsoRot;
    /* 0xAFC */ s16 unk_2AC;
    /* 0xAFE */ s16 unk_2AE;
    /* 0xB00 */ u16 unk_2B0;
    /* 0xB02 */ u16 unk_2B2;
    /* 0xB04 */ u16 unk_2B4;
} EnMm3;

// mm's object_mm_Anim_00A4E0, as an index.
#define OBJECT_MM_ANIM_00A4E0 6
#define ENMM3_ANIM_5 5

extern ColliderCylinderInit sEnMm3CylinderInit;      // 0x0067D5A8, mm's sCylinderInit
extern CollisionCheckInfoInit2 sEnMm3ColChkInfoInit; // 0x0067D5E0, mm's sColChkInfoInit
extern struct AnimationInfo sEnMm3AnimationInfo[];   // 0x0067D5EC, mm's sAnimationInfo

void EnMm3_Init(Actor* thisx, PlayState* play);   // 0x324ED8
void EnMm3_Update(Actor* thisx, PlayState* play); // 0x39FF7C

void func_80A6F2C8(EnMm3* self, PlayState* play); // 0x3A0010
void func_80A6F9DC(EnMm3* self, PlayState* play); // 0x2E4434
void func_80A6FEEC(EnMm3* self, PlayState* play); // 0x362B98
// z_en_mm3.cpp's func_80A6F2C8 inlines it; func_80A6FEEC calls it out of line.
void func_80A6F9C8(EnMm3* self); // 0x3FE41C

// MM3D's Bombers' Notebook event ids: MET_POSTMAN is mm's; mm's 0x2B RECEIVED_POSTMAN_HP is 10 higher in MM3D, as
// z_en_test3.h's RECEIVED_PENDANT_OF_MEMORIES is; 69 is an event of MM3D's own, past mm's last.
#define BOMBERS_NOTEBOOK_EVENT_MET_POSTMAN 11
#define BOMBERS_NOTEBOOK_EVENT_RECEIVED_POSTMAN_HP 53
#define BOMBERS_NOTEBOOK_EVENT_69 69

#ifdef __cplusplus
}
#endif

#endif
