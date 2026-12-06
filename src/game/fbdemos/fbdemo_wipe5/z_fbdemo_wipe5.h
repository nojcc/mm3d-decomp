// A wipe transition. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/fbdemos/ovl_fbdemo_wipe5/z_fbdemo_wipe5.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_FBDEMO_WIPE5_H
#define MM3D_Z_FBDEMO_WIPE5_H

#include "global.h"

typedef struct {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 isDone;
} TransitionWipe5; // size = 0x14 (at least)

#endif
