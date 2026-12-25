/* armcc 5.04 b82 matched TU. */
/* FUN_00193008 (0x193008): takes index 0 or 1 of D_007C16F8 for an effect that has none. FUN_001cba7c (0x1CBA7C):
 * while the output is on, sets its value for an index and passes it on to the voices. Written from the game's code. */
#include "sdk/sound.h"
#include "unk_voices.h"

extern "C" {

bool FUN_00193008(Unk193008* self, s32 index) {
    if (!self->unk_0C || self->index != -1) {
        return false;
    }
    if (index != 0 && index != 1) {
        return false;
    }
    if (!FUN_001c1608(FUN_001c15fc(), 1, index)) {
        return false;
    }
    self->index = index;
    return true;
}

void FUN_001cba7c(Unk162EC0* self, s32 i, f32 value) {
    if (self->unk_00) {
        self->unk_0C[i] = value;
        FUN_001b4924(&D_007C1754, i, value);
    }
}
}
