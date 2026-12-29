// The object FUN_00160c1c fills: models and draw lists carved out of one block. Nothing names it.
#ifndef MM3D_UNK_160C1C_H
#define MM3D_UNK_160C1C_H

#include "global.h"
#include "grezzo/class_0063c030.h"
#include "unk_79cec0.h"

// One draw list's entries, 0x24 bytes.
struct Unk160C1CEntries {
    char unk_00[0x24];
};

// The description at 0x61D200, the first 0x120 bytes of what FUN_00194bd4 copies.
struct Unk160C1CDesc {
    /* 0x000 */ const void* entries;
    /* 0x004 */ char unk_004[0x118];
    /* 0x11C */ s32 unk_11C;
}; // size = 0x120

// The one block that all of it is made in.
struct Unk160C1CBlock {
    /* 0x000 */ void* models[80];
    /* 0x140 */ Unk160C1CEntries entries[64];
    /* 0xA40 */ struct Unk63C030* unk_A40[64];
    /* 0xB40 */ Unk79CEC0* lists[64];
}; // size = 0xC40

struct Unk160C1C {
    /* 0x00 */ void** unk_00; // models, unk_06 of them
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ void* cmb;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ struct Unk63C030** unk_10; // unk_0E of them
    /* 0x14 */ Unk79CEC0** unk_14;        // unk_0E draw lists
    /* 0x18 */ Unk160C1CEntries* unk_18;
    /* 0x1C */ Unk160C1CBlock* unk_1C;
};

extern "C" {
extern const Unk160C1CDesc D_0061D200;
void FUN_00167b10(struct Unk63C030* self, s32 index, const Color_RGBAf* color); // 0x167B10
}

#endif
