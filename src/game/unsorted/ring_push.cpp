/* armcc 5.04 b82 matched TU. */
/* FUN_00135690 stores a pointer in a 16-entry ring at +0xB8 of its object and advances the index at +0x1F8 (signed,
 * so the modulo keeps armcc's sign fix-up). FUN_0011d8bc pushes three at a time. Written from the game's code. */
#include "global.h"

struct Unk135690 {
    /* 0x000 */ char unk_000[0xB8];
    /* 0x0B8 */ void* ring[16];
    /* 0x0F8 */ char unk_0F8[0x100];
    /* 0x1F8 */ s32 ringIndex;
};

extern "C" void FUN_00135690(Unk135690* self, void* item) {
    self->ring[self->ringIndex] = item;
    self->ringIndex = (self->ringIndex + 1) % 16;
}
