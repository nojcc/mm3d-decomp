/* armcc 5.04 b82 matched TU. */
/* FUN_001099ac (0x1099AC): copies the block at +0x30 (its pointer and size) to its destination and returns the
 * destination plus the size rounded down to 4. Written from the game's code. */
#include "global.h"

typedef struct Unk1099AC {
    /* 0x0 */ char unk_0[0x30];
    /* 0x30 */ void* data;
    /* 0x34 */ u32 size;
} Unk1099AC;

extern "C" {

u8* FUN_001099ac(Unk1099AC* self, u8* dest) {
    memcpy(dest, self->data, self->size);
    return dest + (self->size & ~3);
}
}
