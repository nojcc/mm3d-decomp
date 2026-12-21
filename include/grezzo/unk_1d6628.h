// Two objects FUN_001cb900 resets through the pointers at +0x34 and +0x38 of each of its eight-byte entries. Their
// classes are not known; the fields are as far as the reset functions read them.
#ifndef MM3D_GREZZO_UNK_1D6628_H
#define MM3D_GREZZO_UNK_1D6628_H

#include "global.h"

struct Unk1D6628 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ char unk_14[0x8];
    /* 0x1C */ u32 unk_1C[14]; // unk_55 of them are in use
    /* 0x54 */ char unk_54[0x1];
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56; // set while the fields hold something; the reset clears it
};

struct Unk1D6780Pair {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
};

struct Unk1D6780 {
    /* 0x000 */ char unk_000[0x3C];
    /* 0x03C */ u32 unk_03C[2];
    /* 0x044 */ char unk_044[0x8];
    /* 0x04C */ u32 unk_04C[2];
    /* 0x054 */ char unk_054[0x8];
    /* 0x05C */ Unk1D6780Pair unk_05C[2];
    /* 0x06C */ char unk_06C[0x10];
    /* 0x07C */ u32 unk_07C[2];
    /* 0x084 */ char unk_084[0x80];
    /* 0x104 */ u8 unk_104; // set while the fields hold something; the reset clears it
};

#endif
