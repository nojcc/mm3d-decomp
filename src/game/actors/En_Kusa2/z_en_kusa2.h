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
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ EnKusa2ActionFunc actionFunc;
    /* 0x254 */ char unk_254[0x36];
    /* 0x28A */ s16 unk_28A; // mm's unk_1CA
} EnKusa2;

void func_80A5DC98(EnKusa2* self, PlayState* play); // 0x312BC8
void func_80A5EA48(Actor* thisx, PlayState* play);  // 0x4F555C

#ifdef __cplusplus
}
#endif

#endif
