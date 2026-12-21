// The object whose +4 points to records of 0x180 bytes, each with six 0x18-byte float entries at +0xE8. The caller
// at 0x239334 reads the floats FUN_0023d590, FUN_0023d5d4 and FUN_0023d5f8 copy out with VFP loads. Its name and
// purpose are not known.
#ifndef MM3D_GREZZO_UNK_23D590_H
#define MM3D_GREZZO_UNK_23D590_H

#include "types.h"

struct Unk23D590Entry {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
}; // size = 0x18

struct Unk23D590Record {
    /* 0x000 */ char unk_000[0xE8];
    /* 0x0E8 */ Unk23D590Entry entries[6];
    /* 0x178 */ char unk_178[0x8];
}; // size = 0x180

struct Unk23D590 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ Unk23D590Record* records;

    void FUN_0023d590(s32 record, s32 index, f32* out); // 0x23D590
    void FUN_0023d5d4(s32 record, s32 index, f32* out); // 0x23D5D4
    void FUN_0023d5f8(s32 record, s32 index, f32* out); // 0x23D5F8
};

#endif
