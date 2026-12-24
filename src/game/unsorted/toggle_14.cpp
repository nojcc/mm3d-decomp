/* FUN_00156ab0 (0x156AB0) flips an object's index at +0x14 between 0 and 1 when the byte at +0x18 is set, and
 * FUN_0015aa4c (0x15AA4C) returns the current one of its two buffers at +4 plus an offset; its class has no header
 * (0x1419EC calls both). Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "unk_156ab0.h"

extern "C" {

void FUN_00156ab0(Unk156AB0* self) {
    if (self->unk_18) {
        self->unk_14 = 1 - self->unk_14;
    }
}

u8* FUN_0015aa4c(Unk156AB0* self, s32 offset) {
    return self->unk_04[self->unk_14] + offset;
}
}
