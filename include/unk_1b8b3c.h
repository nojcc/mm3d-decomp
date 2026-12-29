// What FUN_001b8b3c (0x1B8B3C) fills in: an area's size and two textures' block sizes, all in blocks, and what follows
// from them.
#ifndef MM3D_UNK_1B8B3C_H
#define MM3D_UNK_1B8B3C_H

#include "types.h"

struct Unk1B8B3C {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 width;
    /* 0x08 */ s32 height;
    /* 0x0C */ s32 unk_0C; // the first texture's block, down1 and across1
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14; // the second's, down2 and across2
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C; // the larger down
    /* 0x20 */ s32 unk_20; // the larger across
    /* 0x24 */ s32 unk_24; // set to -1
    /* 0x28 */ s32 unk_28; // set to -1
    /* 0x2C */ s32 unk_2C; // cleared
    /* 0x30 */ s32 unk_30; // cleared
    /* 0x34 */ s32 unk_34; // unk_1C * unk_20 over the first block's size
    /* 0x38 */ s32 unk_38; // unk_1C * unk_20 over the second block's size
    /* 0x3C */ s32 unk_3C; // how many blocks of unk_1C by unk_20 the area holds
}; // size = 0x40 (at least)

#endif
