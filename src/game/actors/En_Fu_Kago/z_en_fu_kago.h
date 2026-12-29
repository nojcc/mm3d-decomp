// The Honey & Darling minigame's basket. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fu_Kago/z_en_fu_kago.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FU_KAGO_H
#define MM3D_Z_EN_FU_KAGO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFuKago;

typedef void (*EnFuKagoActionFunc)(struct EnFuKago*, PlayState*);

typedef struct EnFuKago {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ void* model;     // MM3D's: EnFuKago_Init hands it to FUN_001f4fec
    /* 0x210 */ void* models[6]; // MM3D's: likewise, with sEnFuKagoModelIndices
    /* 0x228 */ EnFuKagoActionFunc actionFunc;
    /* 0x22C */ ColliderSphere collider;
    /* 0x294 */ u8 unk_294[0x180]; // mm's unk_1B8[6]
    /* 0x414 */ s16 unk_338;
    /* 0x416 */ s16 unk_33A;
    /* 0x418 */ s16 unk_33C;
} EnFuKago;

void func_80ACF9A8(EnFuKago* self, PlayState* play); // 0x3209A0
void FUN_004b7500(EnFuKago* self, PlayState* play);  // 0x4B7500: mm's func_80ACF9FC
void FUN_00458204(EnFuKago* self, PlayState* play);  // 0x458204: mm's func_80ACFA78
void func_80AD0288(EnFuKago* self, PlayState* play); // 0x39907C
void EnFuKago_Update(Actor* thisx, PlayState* play); // 0x4581D4
void EnFuKago_Init(Actor* thisx, PlayState* play);   // 0x3FA720

extern s32 sEnFuKagoModelIndices[6];           // 0x624800
extern ColliderSphereInit sEnFuKagoSphereInit; // 0x676090

#ifdef __cplusplus
}
#endif

#endif
