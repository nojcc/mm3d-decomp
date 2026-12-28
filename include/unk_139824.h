// A heap of blocks kept in a circular list, such as the two of D_007B1558.
#ifndef MM3D_UNK_139824_H
#define MM3D_UNK_139824_H

#include "global.h"

typedef struct Unk139824Block {
    /* 0x0 */ struct Unk139824Block* prev;
    /* 0x4 */ struct Unk139824Block* next;
    /* 0x8 */ char* start;
    /* 0xC */ s32 size; // negative while the block is taken
} Unk139824Block;       // size = 0x10

typedef struct Unk139824 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ Unk139824Block head;
    /* 0x1C */ s32 count; // blocks in the list
    /* 0x20 */ char unk_20[0x4];
    /* 0x24 */ s32 unk_24; // less the size of each block freed
    /* 0x28 */ u32 unk_28;
} Unk139824; // size = 0x2C

#ifdef __cplusplus
extern "C" {
#endif

// Joins a free block with its free neighbours and returns the block that is left.
Unk139824Block* FUN_00139824(Unk139824* self, Unk139824Block* block); // 0x139824

// Takes a block of size bytes, aligned, from the heap.
void* FUN_0012b2c0(Unk139824* self, s32 size, s32 align, s32 fromFront); // 0x12B2C0

#ifdef __cplusplus
}
#endif

#endif
