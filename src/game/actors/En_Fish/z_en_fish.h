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

typedef struct EnFish {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x70];
    /* 0x268 */ SkelAnime skelAnime;
    /* 0x2F0 */ char unk_2F0[0x1A4];
    /* 0x494 */ EnFishUnkFunc unkFunc;
    /* 0x498 */ s16 unk_240; // mm's names, after their offsets there
    /* 0x49A */ char unk_49A[0x6];
    /* 0x4A0 */ s32 updBgCheckInfoFlags;
    /* 0x4A4 */ f32 unk_24C;
    /* 0x4A8 */ char unk_4A8[0x14];
    /* 0x4BC */ s16 unk_264;
    /* 0x4BE */ char unk_4BE[0x2];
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
} EnFish;

// MM3D's animations are indices; mm's gameplay_keep_Anim_02F0EC is this one.
#define ENFISH_ANIM_SWIM ((struct AnimationHeader*)21)

void func_8091E070(EnFish* self);                  // 0x543B08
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
