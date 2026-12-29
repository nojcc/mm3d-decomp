/* armcc 5.04 b82 matched TU. */
/* FUN_00198690 (0x198690): sets the two halfwords and the float between them. Written from the game's code. */
#include "unk_198690.h"

extern "C" {

void FUN_00198690(Unk198690* self, u16 a, u16 b, f32 value) {
    self->unk_0000.unk_000 = a;
    self->unk_0000.unk_004 = value;
    self->unk_0000.unk_002 = b;
}
}
