// The object Boss_03 keeps at +0xF08: at +4, the block whose count FUN_00610034 returns. Boss_03 (0x2541A0) reads
// offsets from the block at +0x18 and hands an entry to 0x60FD70. Its class is not known.
#ifndef MM3D_UNK_610034_H
#define MM3D_UNK_610034_H

#include "global.h"

struct Unk610034Data {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ s32 count;
};

struct Unk610034 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk610034Data* data;
};

extern "C" {
s32 FUN_00610034(Unk610034* self); // 0x610034
}

#endif
