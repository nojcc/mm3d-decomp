// The light the Mirror Shield reflects. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Mir_Ray3/z_mir_ray3.h, as far as EnKnight_Retreat reads it.
#ifndef MM3D_Z_MIR_RAY3_H
#define MM3D_Z_MIR_RAY3_H

#include "global.h"

typedef struct MirRay3 {
    /* 0x000 */ char unk_000[0x354];
    /* 0x354 */ f32 unk_354; // mm's unk_214
} MirRay3;

#endif
