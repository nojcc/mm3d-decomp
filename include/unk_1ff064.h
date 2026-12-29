// What a Model's unk_9C points at: the materials whose constant colours FUN_001ff064 sets.
#ifndef MM3D_UNK_1FF064_H
#define MM3D_UNK_1FF064_H

#include "global.h"

struct Unk1FF064Material {
    /* 0x000 */ char unk_000[0x2];
    /* 0x002 */ u16 unk_002;
    /* 0x004 */ char unk_004[0x17C];
}; // size = 0x180

struct Unk1FF064 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ Unk1FF064Material* materials;
};

extern "C" {
Color_RGBAf* FUN_0022de38(Unk1FF064* self, s32 materialIndex, s32 constantIndex); // 0x22DE38: a constant colour
void FUN_00223db8(Unk1FF064* self, s32 materialIndex, s32 constantIndex, Color_RGBAf* color); // 0x223DB8: sets it
}

#endif
