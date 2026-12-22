/* armcc 5.04 b82 matched TU. */
/* FUN_00138e20 (0x138E20): gives its arena a new block of a size, after freeing the one it had, or none when there is
 * no room. Written from the game's code. */
#include "global.h"
#include "gamealloc.h"
#include "tha.h"

typedef struct Unk138E20 {
    /* 0x000 */ char unk_000[0x114];
    /* 0x114 */ TwoHeadArena arena;
    /* 0x124 */ GameAlloc alloc;
} Unk138E20;

extern "C" {

void FUN_00138e20(Unk138E20* self, size_t size) {
    GameAlloc* alloc = &self->alloc;
    void* block = self->arena.start;

    FUN_001393b8((char*)&self->arena);
    FUN_0014d774((struct Unk14D774*)alloc, (u8*)block);
    block = GameAlloc_Malloc(alloc, size);
    if (block != NULL) {
        THA_Init(&self->arena, block, size);
    } else {
        THA_Init(&self->arena, NULL, 0);
    }
}
}
