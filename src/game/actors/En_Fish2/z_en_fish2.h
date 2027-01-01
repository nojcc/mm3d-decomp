// The Marine Research Lab's big fish. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fish2/z_en_fish2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FISH2_H
#define MM3D_Z_EN_FISH2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFish2;

#define OBJECT_FB_LIMB_MAX 23
#define FISH2_SKEL_ANIM_0013AC 4 // object_fb_Anim_0013AC's index in the object
typedef void (*EnFish2ActionFunc)(struct EnFish2*, PlayState*);

typedef struct EnFish2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[OBJECT_FB_LIMB_MAX];
    /* 0x730 */ SkelJoint morphTable[OBJECT_FB_LIMB_MAX];
    /* 0xBDC */ PlayState* play; // MM3D only: func_80B28478 reads mm's file statics through it
    /* 0xBE0 */ EnFish2ActionFunc actionFunc;
    /* 0xBE4 */ s32 animIndex;
    /* 0xBE8 */ s32 unk_2B0; // mm's names, after their offsets there
    /* 0xBEC */ s16 unk_2B4;
    /* 0xBEE */ s16 unk_2B6;
    /* 0xBF0 */ s16 unk_2B8;
    /* 0xBF2 */ s16 csIdList[3];
    /* 0xBF8 */ s32 unk_2C0;
    /* 0xBFC */ s32 unk_2C4;
    /* 0xC00 */ u8 unk_2C8;
    /* 0xC02 */ s16 subCamId;
    /* 0xC04 */ f32 animEndFrame;
    /* 0xC08 */ char unk_C08[0x4];
    /* 0xC0C */ f32 unk_2D4;
    /* 0xC10 */ f32 unk_2D8;
    /* 0xC14 */ Vec3f subCamEye;
    /* 0xC20 */ Vec3f subCamAt;
    /* 0xC2C */ Vec3f unk_2F4;
    /* 0xC38 */ Vec3f unk_300;
    /* 0xC44 */ Vec3f unk_30C;
    /* 0xC50 */ Vec3f unk_318;
    /* 0xC5C */ Vec3f unk_324;
    /* 0xC68 */ f32 unk_330;
    /* 0xC6C */ f32 unk_334;
    /* 0xC70 */ f32 unk_338;
    /* 0xC74 */ f32 unk_33C;
    /* 0xC78 */ s32 unk_340;
    /* 0xC7C */ s32 unk_344;
    /* 0xC80 */ s16 unk_348;
    /* 0xC82 */ s16 unk_34A;
    /* 0xC84 */ s16 unk_34C;
    /* 0xC88 */ Actor* unk_350;
    /* 0xC8C */ struct EnFish2* unk_354;
    /* 0xC90 */ ColliderJntSph collider;
    /* 0xCB0 */ ColliderJntSphElement colliderElements[2];
    /* 0xD50 */ char unk_D50[0x280];
    /* 0xFD0 */ void* unk_FD0;
} EnFish2; // size = 0xFD4, the profile's

#define FISH2_ANIM_0 0 // mm's EnFish2Animation
#define FISH2_ANIM_2 2
#define FISH2_ANIM_3 3
#define FISH2_ANIM_5 5
void func_80B28B5C(EnFish2* self);                     // 0x309D74
void EnFish2_ChangeAnim(EnFish2* self, s32 animIndex); // 0x2F6608

extern f32 D_00675C30[]; // mm's D_80B2B370
extern s32 sEnFish2Animations[];
extern u8 sEnFish2AnimationModes[];

s32 func_80B28478(EnFish2* self);                   // 0x2B9C24
void func_80B289DC(EnFish2* self, PlayState* play); // 0x3F9F2C
void FUN_005390c8(EnFish2* self, PlayState* play);  // 0x5390C8, mm's func_80B293C4
void FUN_002a9a60(EnFish2* self, PlayState* play);  // 0x2A9A60
void func_80B28C14(EnFish2* self, PlayState* play); // 0x566C9C
void func_80B297FC(EnFish2* self, PlayState* play); // 0x2C7C9C
void func_80B2A01C(EnFish2* self, PlayState* play); // 0x490024
void func_80B2A094(EnFish2* self, PlayState* play); // 0x3BBDC4
void func_80B2A23C(EnFish2* self, PlayState* play); // 0x490084

#ifdef __cplusplus
}
#endif

#endif
