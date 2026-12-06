// A wipe transition. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/fbdemos/ovl_fbdemo_wipe4/z_fbdemo_wipe4.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_FBDEMO_WIPE4_H
#define MM3D_Z_FBDEMO_WIPE4_H

#include "global.h"

typedef struct TransitionWipe4 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ f32 baseSpeed;
    /* 0x0C */ f32 progress;
    /* 0x10 */ u8 direction;
    /* 0x11 */ u8 colorType;
    /* 0x12 */ u8 speedType;
    /* 0x13 */ u8 isDone;
} TransitionWipe4; // size = 0x14 (at least)

#endif
