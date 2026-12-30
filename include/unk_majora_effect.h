// The effects FUN_005ef31c and FUN_005ef79c set up, with MajoraEffect.cpp's allocations (lines 175 to 417). No assert
// string names the classes and no zeldaret counterpart, so the names are placeholders.
#ifndef MM3D_UNK_MAJORA_EFFECT_H
#define MM3D_UNK_MAJORA_EFFECT_H

#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "unk_168600.h"
#include "unk_17e3c4.h"
#include "unk_79cec0.h"

// The model FUN_00167030 makes (0x3A8 bytes), as far as these functions write it.
typedef struct Unk167030 {
    /* 0x000 */ char unk_000[0x2B0];
    /* 0x2B0 */ f32 unk_2B0;
} Unk167030;

typedef struct Unk5EF31C {
    /* 0x00 */ Unk167030* unk_00;
    /* 0x04 */ Unk17E3C4* unk_04;
    /* 0x08 */ Unk79CEC0* unk_08;
    /* 0x0C */ Unk1F202C* unk_0C[3];
} Unk5EF31C;

typedef struct Unk5EF79C {
    /* 0x00 */ Unk167030* unk_00;
    /* 0x04 */ Unk17E3C4* unk_04;
    /* 0x08 */ Unk79CEC0* unk_08;
    /* 0x0C */ Unk1F202C* unk_0C[2];
} Unk5EF79C;

extern "C" {
void FUN_005ef4b0(Unk5EF31C* self); // 0x5EF4B0: frees what FUN_005ef31c made
void FUN_005ef93c(Unk5EF79C* self); // 0x5EF93C: the same for FUN_005ef79c
extern const Unk79CEC0Desc D_00650040;
extern const Unk79CEC0Desc D_0064FF1C;
extern const s32 D_00650194[3];
extern const s32 D_0064FF14[2];
extern Unk1F1EBCDesc D_0061D6F4[3];
extern Unk1F1EBCDesc D_0061D6A4[2];
extern const f32 D_00650164[]; // both go to FUN_0020af3c
extern const f32 D_006B1DC8[];
}

#endif
