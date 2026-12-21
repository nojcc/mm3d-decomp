/* armcc 5.04 b82 matched TU. */
/* FUN_00146330: FUN_001361bc's buffer pick (src/game/unsorted/current_buffer.cpp) for an object whose fields sit four
 * bytes lower: of the two buffers at +0x18, the one bit 0 of +0x15 picks when the byte at +0x14 is 1, else the first.
 * Called from 0x14115C, 0x1F1A94, 0x33BDF8 and 0x5E48B8. Written from the game's code; no assert string names the
 * file. */
#include "global.h"

struct Unk146330 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ u8 unk_14; // 1: two buffers, picked by bit 0 of unk_15
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ char unk_16[0x2];
    /* 0x18 */ void* buffers[2];
};

extern "C" void* FUN_00146330(Unk146330* self) {
    if (self->unk_14 == 1) {
        return self->buffers[self->unk_15 & 1];
    }
    return self->buffers[0];
}
