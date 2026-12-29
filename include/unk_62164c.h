// The constants FUN_0015a3f0 (Luminary.cpp) makes the sky's glows from.
#ifndef MM3D_UNK_62164C_H
#define MM3D_UNK_62164C_H

#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c030.h"
#include "grezzo/class_0063c740.h"
#include "unk_14d7a4.h"
#include "unk_79cec0.h"
#include "z_eff_shield_particle.h"

// Luminary.cpp's constants, as far as this function reads them.
struct Unk62164CStatics {
    /* 0x000 */ Unk1F1A30Desc lists[3]; // FUN_001983f8's draw lists
    /* 0x348 */ Unk79CEC0Desc desc;     // the draw lists' description
};

extern "C" {
extern const Unk62164CStatics D_0062164C;
extern const Unk1F1EBCDesc D_00621C44;
void FUN_00194bb4(Unk79CEC0* self, s32 index, Unk63BADC* src); // 0x194BB4
}

#endif
