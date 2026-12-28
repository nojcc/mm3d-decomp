// A vertex buffer object with one or two GL buffers: FUN_001328cc (0x1328CC) clears it, FUN_00132814 (0x132814)
// makes the buffers and FUN_001996cc (0x1996CC) copies into the current one. Written from the game's code.
#ifndef MM3D_UNK_1996CC_H
#define MM3D_UNK_1996CC_H

#include "global.h"

struct Unk1996CCBuffer {
    /* 0x00 */ u32 ids[2];
    /* 0x08 */ u32 location; // OR-ed with 0x8892 (GL_ARRAY_BUFFER) as the data's target
    /* 0x0C */ u32 size;
    /* 0x10 */ const void* data;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u8 twice;    // 1: two buffers
    /* 0x19 */ u8 which;    // the current one, in its low bit
    /* 0x1C */ s32 addr[2]; // each buffer's address (parameter 0x6791)
}; // size = 0x24

#endif
