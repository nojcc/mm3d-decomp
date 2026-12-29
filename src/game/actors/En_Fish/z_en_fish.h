// The fish that swim in ponds and bottles. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fish/z_en_fish.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FISH_H
#define MM3D_Z_EN_FISH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFish;

typedef void (*EnFishUnkFunc)(Actor*, PlayState*);

typedef enum EnFishType {
    /* -1 */ ENFISH_MINUS1 = -1,
    /*  0 */ ENFISH_0,
    /*  1 */ ENFISH_1,
    /*  2 */ ENFISH_2
} EnFishType;

typedef struct EnFish {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderJntSph collider;
    /* 0x218 */ ColliderJntSphElement colliderElements[1];
    /* 0x268 */ SkelAnime skelAnime;
    /* 0x2F4 */ char unk_2F4[0x1A0];
    /* 0x494 */ EnFishUnkFunc unkFunc;
    /* 0x498 */ s16 unk_240; // mm's names, after their offsets there
    /* 0x49A */ s16 unk_242;
    /* 0x49C */ s16 unk_244;
    /* 0x49E */ s16 unk_246;
    /* 0x4A0 */ s32 updBgCheckInfoFlags;
    /* 0x4A4 */ f32 unk_24C;
    /* 0x4A8 */ f32 unk_250;
    /* 0x4AC */ f32 unk_254;
    /* 0x4B0 */ f32 unk_258;
    /* 0x4B4 */ f32 unk_25C;
    /* 0x4B8 */ f32 unk_260;
    /* 0x4BC */ s16 unk_264;
    /* 0x4BE */ s16 unk_266;
    /* 0x4C0 */ s16 unk_268;
    /* 0x4C2 */ s16 unk_26A;
    /* 0x4C4 */ s16 unk_26C;
    /* 0x4C6 */ s16 unk_26E;
    /* 0x4C8 */ s16 unk_270;
    /* 0x4CA */ s16 unk_272;
    /* 0x4CC */ char unk_4CC[0x2];
    /* 0x4CE */ s8 unk_276;
    /* 0x4CF */ char unk_4CF[0x1];
    /* 0x4D0 */ s8 unk_278;
    /* 0x4D1 */ s8 unk_279;
} EnFish;

// MM3D's animations are indices; mm's gameplay_keep_Anim_02F0EC is this one.
#define ENFISH_ANIM_SWIM ((struct AnimationHeader*)21)

void func_8091E9A4(EnFish* self);                  // 0x386A6C
void func_8091EAF0(Actor* thisx, PlayState* play); // 0x3866F8
void func_8091ED70(Actor* thisx, PlayState* play); // 0x5917D4
void func_8091EFE8(Actor* thisx, PlayState* play); // 0x25FF80
void FUN_00431518(Actor* thisx, PlayState* play);  // 0x431518, mm's EnFish_Draw
void func_8091E070(EnFish* self);                  // 0x543B08
void func_8091E5EC(EnFish* self);                  // 0x590E44
void func_8091DD48(EnFish* self);                  // 0x2D81AC
void func_8091DF68(Actor* thisx, PlayState* play); // 0x527CA4
void func_8091E128(Actor* thisx, PlayState* play); // 0x517B8C
void func_8091E2E0(EnFish* self);                  // 0x25F8B8
void func_8091E34C(Actor* thisx, PlayState* play); // 0x52381C
void func_8091E658(Actor* thisx, PlayState* play); // 0x519C78

#ifdef __cplusplus
}
#endif

#endif
