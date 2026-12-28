// The spider-house man, as seen through the telescope. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sth2/z_en_sth2.h, as far as EnSth2_Init reads it.
#ifndef MM3D_Z_EN_STH2_H
#define MM3D_Z_EN_STH2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSth2;

typedef void (*EnSth2ActionFunc)(struct EnSth2*, PlayState*);

typedef struct EnSth2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x70C];
    /* 0x904 */ s16 unused;
    /* 0x906 */ u8 objectSlot;
    /* 0x907 */ char unk_907[0x1];
    /* 0x908 */ EnSth2ActionFunc actionFunc;
} EnSth2;

void EnSth2_Init(Actor* thisx, PlayState* play);            // 0x3684F4
void FUN_003d5704(Actor* thisx, PlayState* play);           // 0x3D5704, mm's EnSth2_UpdateActionFunc
void EnSth2_UpdateSkelAnime(EnSth2* self, PlayState* play); // 0x58A640

#ifdef __cplusplus
}
#endif

#endif
