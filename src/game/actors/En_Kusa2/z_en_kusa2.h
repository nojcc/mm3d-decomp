// The Keaton grass ring. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kusa2/z_en_kusa2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_KUSA2_H
#define MM3D_Z_EN_KUSA2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnKusa2;

// mm's, as far as func_80A5C718 reads it.
typedef struct EnKusa2UnkBssSubStruct {
    /* 0x00 */ Vec3f unk_00;
    /* 0x0C */ Vec3f unk_0C;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
} EnKusa2UnkBssSubStruct;

typedef void (*EnKusa2ActionFunc)(struct EnKusa2*, PlayState*);

typedef struct EnKusa2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ EnKusa2ActionFunc actionFunc;
    /* 0x254 */ char unk_254[0x2A];
    /* 0x27E */ s8 unk_27E; // mm's unk_1BE
    /* 0x27F */ char unk_27F[0x1];
    /* 0x280 */ struct EnKusa2* unk_280; // mm's unk_1C0
    /* 0x284 */ char unk_284[0x4];
    /* 0x288 */ s16 unk_288; // mm's unk_1C8
    /* 0x28A */ s16 unk_28A; // mm's unk_1CA
    /* 0x28C */ s16 unk_28C; // mm's unk_1CC
    /* 0x28E */ char unk_28E[0x1];
    /* 0x28F */ u8 unk_28F; // mm's unk_1CF
    /* 0x290 */ s8 unk_290; // mm's unk_1D0
    /* 0x291 */ s8 unk_291; // mm's unk_1D1
    /* 0x292 */ char unk_292[0x2];
    /* 0x294 */ void* model;
    /* 0x298 */ void* models[10];
    /* 0x2C0 */ PlayState* unk_2C0;
} EnKusa2;

#define ENKUSA2_GET_1(thisx) ((thisx)->params & 1)

extern InitChainEntry sEnKusa2InitChain[];        // 0x0067C484, mm's sInitChain
extern ColliderCylinderInit sEnKusa2CylinderInit; // 0x0067C428, mm's sCylinderInit
extern Vec3s D_80A5EAFC;                          // 0x0067C41A
extern u32 D_80A5F1C0[0x660 / 4];                 // 0x0079AE14

void EnKusa2_Init(Actor* thisx, PlayState* play);   // 0x39DA08
void FUN_004afcdc(EnKusa2* self, PlayState* play);  // 0x4AFCDC, mm's func_80A5D5F4
void func_80A5D7C4(EnKusa2* self, PlayState* play); // 0x312E90
void FUN_004da130(Actor* thisx, PlayState* play);   // 0x4DA130, mm's func_80A5E604
void FUN_0050963c(Actor* thisx, PlayState* play);   // 0x50963C, mm's EnKusa2_Draw
void FUN_00334790(void);                            // 0x334790, mm's func_80A5B508
void FUN_0050d254(Actor* actor, PlayState* play, s32 count, void** models, s32 cmbIndex, s32 arg5); // 0x50D254

void func_80A5DC98(EnKusa2* self, PlayState* play); // 0x312BC8
void func_80A5EA48(Actor* thisx, PlayState* play);  // 0x4F555C
s32 func_80A5BFD8(EnKusa2* self, PlayState* play);  // 0x48EE0C
void func_80A5D9C8(EnKusa2* self, PlayState* play); // 0x344C08
void func_80A5E9B4(Actor* thisx, PlayState* play);  // 0x4F9DE4

#ifdef __cplusplus
}
#endif

#endif
