// Link the Goron, Goron Link in mm's names. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ig/z_en_ig.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_IG_H
#define MM3D_Z_EN_IG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnIg;

#define OBJECT_DAI_LIMB_MAX 21
#define ENIG_GET_PATH_INDEX(thisx) ((thisx)->params & 0xFF)

typedef enum EnIgAnimation {
    /* -1 */ ENIG_ANIM_NONE = -1,
    /*  0 */ ENIG_ANIM_0
} EnIgAnimation;

typedef void (*EnIgActionFunc)(struct EnIg*, PlayState*);

typedef struct EnIg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ZARInfo* zarInfo;
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x4];
    /* 0x288 */ char faceAnims[0x60]; // MM3D's: set up by SkelAnime_SetFaceAnimations from skelAnime
    /* 0x2E8 */ Path* timePath;
    /* 0x2EC */ char unk_2EC[0x18C];
    /* 0x478 */ char unk_478[0xC];
    /* 0x484 */ EnIgActionFunc actionFunc;
    /* 0x488 */ char unk_488[0x44];
    /* 0x4CC */ ColliderCylinder collider1;
    /* 0x524 */ ColliderSphere collider2;
    /* 0x58C */ char unk_58C[0x24];
    /* 0x5B0 */ u8 scheduleResult;
    /* 0x5B1 */ char unk_5B1[0x3];
    /* 0x5B4 */ MsgScript* msgScript;
    /* 0x5B8 */ s32 msgScriptPos;
    /* 0x5BC */ char unk_5BC[0x4];
    /* 0x5C0 */ Actor* unk_2A8; // mm's name, after its offset there
    /* 0x5C4 */ char unk_5C4[0x40];
    /* 0x604 */ SkelJoint jointTable[OBJECT_DAI_LIMB_MAX];
    /* 0xA48 */ SkelJoint morphTable[OBJECT_DAI_LIMB_MAX];
    /* 0xE8C */ u16 unk_3D0; // likewise
    /* 0xE8E */ char unk_E8E[0x1C];
    /* 0xEAA */ s16 unk_3EE; // mm's name, after its offset there
    /* 0xEAC */ char unk_EAC[0x4];
    /* 0xEB0 */ s16 unk_3F4; // mm's name, after its offset there
    /* 0xEB2 */ s16 unk_3F6; // mm's name, after its offset there
    /* 0xEB4 */ MsgScriptCallback msgScriptCallback;
    /* 0xEB8 */ s32 animIndex;
} EnIg;

void EnIg_Init(Actor* thisx, PlayState* play);    // 0x2DFC34
s32 EnIg_ChangeAnim(EnIg* self, s32 animIndex);   // 0x299DB8
void func_80BF2AF8(EnIg* self, PlayState* play);  // 0x36CCAC
s32 func_80BF17BC(Actor* thisx, PlayState* play); // 0x2B3220

extern ColliderCylinderInit sEnIgCylinderInit;      // 0x006798C8
extern ColliderSphereInit sEnIgSphereInit;          // 0x00679900
extern CollisionCheckInfoInit2 sEnIgColChkInfoInit; // 0x00679938

#ifdef __cplusplus
}
#endif

#endif
