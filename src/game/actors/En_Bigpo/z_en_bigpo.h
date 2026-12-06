// The Big Poe actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bigpo/z_en_bigpo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BIGPO_H
#define MM3D_Z_EN_BIGPO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBigpo;

typedef void (*EnBigpoActionFunc)(struct EnBigpo*, PlayState*);

typedef enum EnBigpoType {
    /* 4 */ BIG_POE_TYPE_REVEALED_FIRE = 4
} EnBigpoType;

typedef struct EnBigpo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA0];
    /* 0x298 */ Color_RGBA8 mainColor;
    /* 0x29C */ char unk_29C[0x530];
    /* 0x7CC */ EnBigpoActionFunc actionFunc;
    /* 0x7D0 */ char unk_7D0[0x2];
    /* 0x7D2 */ s16 idleTimer;
} EnBigpo;

void EnBigpo_RevealedFire(Actor* thisx, PlayState* play);         // 0x500F4C
void EnBigpo_RevealedFireGrowing(EnBigpo* self, PlayState* play); // 0x4AEF04

void EnBigpo_AdjustPoAlpha(EnBigpo* self, s32 alphaDiff); // 0x2AF040

#ifdef __cplusplus
}
#endif

#endif
