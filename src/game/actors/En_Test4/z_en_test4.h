// The Three-Day clock events. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Test4/z_en_test4.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TEST4_H
#define MM3D_Z_EN_TEST4_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnTest4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s8 daytimeIndex; // See `ThreeDayDaytime`
    /* 0x1F9 */ char unk_1F9[0x3];
    /* 0x1FC */ u16 nextBellTime; // Next time the bell will sound
} EnTest4;

#ifdef __cplusplus
}
#endif

#endif
