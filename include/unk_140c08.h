// An index buffer object with one or two GL buffers: FUN_00140cc0 (0x140CC0) clears it and FUN_00140c08 (0x140C08)
// makes the buffers. The vertex buffer object's is unk_1996cc.h.
#ifndef MM3D_UNK_140C08_H
#define MM3D_UNK_140C08_H

#include "types.h"

struct Unk140C08 {
    /* 0x00 */ u32 ids[2];
    /* 0x08 */ u32 location; // OR-ed with 0x8893 (GL_ELEMENT_ARRAY_BUFFER) as the data's target
    /* 0x0C */ u32 size;
    /* 0x10 */ const void* data;
    /* 0x14 */ u8 twice;    // 1: two buffers
    /* 0x15 */ u8 unk_15;   // FUN_00140cc0 clears it
    /* 0x18 */ s32 addr[2]; // each buffer's address (parameter 0x6791)
}; // size = 0x20

#endif
