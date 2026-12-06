// Gomess's bats. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Minideath/z_en_minideath.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MINIDEATH_H
#define MM3D_Z_EN_MINIDEATH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnMinideath {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA];
    /* 0x202 */ s16 spawnShapeYaw;
    /* 0x204 */ char unk_204[0x8];
    /* 0x20C */ f32 initialHeightDiffFromParent;
} EnMinideath;

#ifdef __cplusplus
}
#endif

#endif
