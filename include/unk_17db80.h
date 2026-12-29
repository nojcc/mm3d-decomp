// The object FUN_0017db80 (0x17DB80) sets up from a texture's description; FUN_001319d4 has two, 0x2C bytes apart.
#ifndef MM3D_UNK_17DB80_H
#define MM3D_UNK_17DB80_H

#include "types.h"

typedef struct Unk17DB80Data {
    /* 0x00 */ u32 unk_00; // FUN_0016722c's kind
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08; // FUN_001672f8's first argument
    /* 0x0C */ u32 unk_0C; // and its second
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ char unk_14[0xC];
    /* 0x20 */ u32 unk_20;
} Unk17DB80Data;

typedef struct Unk167AD4 {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ char unk_2[0x6];
    /* 0x8 */ s32 unk_8;
    /* 0xC */ char unk_C[0x4];
} Unk167AD4;

typedef struct Unk17DB80 {
    /* 0x00 */ const Unk17DB80Data* unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ Unk167AD4 unk_08;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u32 unk_24;
} Unk17DB80;

extern "C" {
void FUN_00167ad4(Unk167AD4* self, s32 mode, s32 count); // 0x167AD4
u32 FUN_001672f8(u16 format, u16 type);                  // 0x1672F8
}

#endif
