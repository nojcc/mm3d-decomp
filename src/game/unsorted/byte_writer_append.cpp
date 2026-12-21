/* armcc 5.04 b82 matched TU. */
/* FUN_001164e0 (0x1164E0): appends size bytes from src to a byte writer (buffer at +0x4, write position at +0x8) and
 * advances the position; the callers at 0x105F54 and 0x109B5C serialise with it. Written from the game's code: no
 * zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk1164E0 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u8* buffer;
    /* 0x8 */ u32 pos;
} Unk1164E0;

extern "C" {

void FUN_001164e0(Unk1164E0* self, const void* src, u32 size) {
    memcpy(self->buffer + self->pos, src, size);
    self->pos += size;
}
}
