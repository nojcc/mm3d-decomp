/* armcc 5.04 b82 matched TU. */
/* FUN_001099ac (0x1099AC): copies the block at +0x30 (its pointer and size) to its destination and returns the
 * destination plus the size rounded down to 4. Written from the game's code. */
#include "global.h"
#include "unk_6b35b0.h"

extern "C" {

u8* FUN_001099ac(Unk11630C* self, u8* dest) {
    memcpy(dest, self->unk_30, self->unk_34);
    return dest + (self->unk_34 & ~3);
}
}
