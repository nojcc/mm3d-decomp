/* armcc 5.04 b82 matched TU. */
/* FUN_00139824 (0x139824): joins a free block with the block after it and the block before it when they touch, frees
 * the block that is joined, and returns the block that is left. Written from the game's code. */
#include "global.h"

typedef struct Unk139824Block {
    /* 0x0 */ struct Unk139824Block* prev;
    /* 0x4 */ struct Unk139824Block* next;
    /* 0x8 */ s32 start;
    /* 0xC */ s32 size;
} Unk139824Block;

typedef struct Unk139824 {
    /* 0x0 */ char unk_0[0x1C];
    /* 0x1C */ s32 count;
} Unk139824;

static inline void Unk139824_Remove(Unk139824* self, Unk139824Block* block) {
    block->prev->next = block->next;
    block->next->prev = block->prev;
    self->count--;
    FUN_001ccdb4()->Free(block);
}

extern "C" {

Unk139824Block* FUN_00139824(Unk139824* self, Unk139824Block* block) {
    Unk139824Block* next = block->next;
    Unk139824Block* prev;

    if (next->size > 0 && block->start + block->size == next->start) {
        block->size += next->size;
        Unk139824_Remove(self, next);
    }
    prev = block->prev;
    if (prev->size > 0 && block->start - prev->size == prev->start) {
        prev->size += block->size;
        Unk139824_Remove(self, block);
        block = prev;
    }
    return block;
}
}
