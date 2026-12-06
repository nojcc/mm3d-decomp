// The Dinolfos actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DINOFOS_H
#define MM3D_Z_EN_DINOFOS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DINOFOS_COLLIDER_FIRE_START_INDEX 6

typedef struct EnDinofos {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x82B];
    /* 0xAAB */ u8 isDodgingGoronPound;
    /* 0xAAC */ s16 targetRotY;
    /* 0xAAE */ s16 headRotY;
    /* 0xAB0 */ union { // multi-use timer
        s16 timer1;
        s16 actionTimer;
    };
    /* 0xAB2 */ union { // second multi-use timer
        s16 timer2;
        s16 idleTimer;
    };
    /* 0xAB4 */ char unk_AB4[0xD0];
    /* 0xB84 */ ColliderJntSph bodyAndFireCollider;
} EnDinofos;

void EnDinofos_ChooseAction(EnDinofos* self, PlayState* play); // 0x46B040

#ifdef __cplusplus
}
#endif

#endif
