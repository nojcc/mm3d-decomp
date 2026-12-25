/* armcc 5.04 b82 matched TU. */
/* FUN_001c1608 (0x1C1608): takes an index for one kind of user if it is free. FUN_001c1628 (0x1C1628): while the object
 * is on, sets its value for an index and passes it on to the output at 0x7C92B8. Written from the game's code. */
#include "sdk/sound.h"

extern "C" {

bool FUN_001c1608(Unk7C16F8* self, s32 kind, s32 index) {
    if (self->taken[kind][index]) {
        return false;
    }
    self->taken[kind][index] = true;
    return true;
}

void FUN_001c1628(Unk19347C* self, s32 i, f32 value) {
    if (self->unk_00) {
        self->unk_0C[i] = value;
        FUN_001cba7c(&D_007C92B8, i, value);
    }
}
}
