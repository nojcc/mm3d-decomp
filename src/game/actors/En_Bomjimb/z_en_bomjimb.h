// A Bombers member playing hide-and-seek. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bomjimb/z_en_bomjimb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOMJIMB_H
#define MM3D_Z_EN_BOMJIMB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBomjimb;

typedef void (*EnBomjimbActionFunc)(struct EnBomjimb*, PlayState*);

#define ENBOMJIMB_ANIM_RUN 19
#define ENBOMJIMB_ANIM_SIT 9
#define ENBOMJIMB_ANIM_TAUNT 15
#define ENBOMJIMB_ANIM_CAUGHT 21

typedef struct EnBomjimb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x6EC];
    /* 0x970 */ FaceAnimations faceAnims; // MM3D's
    /* 0xB60 */ EnBomjimbActionFunc actionFunc;
    /* 0xB64 */ char unk_B64[0x8];
    /* 0xB6C */ s16 unk_290; // mm's name, after its offset there
    /* 0xB6E */ char unk_B6E[0x2];
    /* 0xB70 */ Vec3f unk_294; // likewise
    /* 0xB7C */ Vec3f unk_2A0; // mm's name
    /* 0xB88 */ char unk_B88[0x2];
    /* 0xB8A */ s16 unk_2AE; // likewise
    /* 0xB8C */ s16 unk_2B0; // likewise
    /* 0xB8E */ s16 unk_2B2; // likewise
    /* 0xB90 */ char unk_B90[0x4];
    /* 0xB94 */ f32 animEndFrame;
    /* 0xB98 */ char unk_B98[0x4];
    /* 0xB9C */ s16 unk_2C0; // likewise
    /* 0xB9E */ s16 unk_2C2; // likewise
    /* 0xBA0 */ s16 unk_2C4; // likewise
    /* 0xBA2 */ char unk_BA2[0x2];
    /* 0xBA4 */ s16 unk_2C8; // likewise
    /* 0xBA6 */ s16 unk_2CA; // likewise
    /* 0xBA8 */ s16 unk_2CC; // likewise
    /* 0xBAA */ char unk_BAA[0x6];
    /* 0xBB0 */ s16 unk_2D4; // mm's name, after its offset there
    /* 0xBB2 */ s16 unk_2D6; // mm's name, after its offset there
    /* 0xBB4 */ char unk_BB4[0x4];
    /* 0xBB8 */ s32 animIndex; // ENBOMJIMB_ANIM_*
    /* 0xBBC */ u8 unk_2E0;    // likewise
    /* 0xBBD */ char unk_BBD[0x3];
    /* 0xBC0 */ Actor* unk_2E4; // likewise
    /* 0xBC4 */ ColliderCylinder collider;
} EnBomjimb;

#define ENBOMJIMB_ANIM_DAZED 8

s32 EnBomjimb_OverrideLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x3F7804
void func_80C02A14(EnBomjimb* self, PlayState* play);                               // 0x568CFC
void func_80C01494(EnBomjimb* self);                                                // 0x30BDF8
void func_80C014E4(EnBomjimb* self, PlayState* play);                               // 0x56E75C
void FUN_00508428(EnBomjimb* self);                                                 // 0x508428
void func_80C0201C(EnBomjimb* self, PlayState* play);                               // 0x38050C
void func_80C02DAC(EnBomjimb* self, PlayState* play);                               // 0x575588

s32 func_80C012FC(EnBomjimb* self, PlayState* play); // 0x317890
void FUN_004e7a50(EnBomjimb* self, PlayState* play);
s32 func_80C013B4(EnBomjimb* self);                                       // 0x2C0BD8
s32 func_80C013F0(EnBomjimb* self, PlayState* play);                      // 0x3F05F8
void func_80C0217C(EnBomjimb* self, PlayState* play);                     // 0x557110
void func_80C02570(EnBomjimb* self, PlayState* play);                     // 0x2FAF50
void func_80C0250C(EnBomjimb* self);                                      // 0x41372C
void EnBomjimb_ChangeAnim(EnBomjimb* self, s32 animIndex, f32 playSpeed); // 0x2F7078
void FUN_00490b3c(EnBomjimb* self, PlayState* play);                      // 0x490B3C
void func_80C02704(EnBomjimb* self, PlayState* play);                     // 0x278F40

static inline void func_80C012E0(EnBomjimb* self) {
    self->unk_2C0 = 0;
    self->unk_2AE = 0;
    self->unk_2B0 = 0;
    self->unk_2CC = 0;
    self->unk_290 = 0;
}

#ifdef __cplusplus
}
#endif

#endif
