/* armcc 5.04 b82 matched TU. */
/* FUN_001d0344 (0x1D0344): calls FUN_001d649c on D_007C92B8 when the first byte of its
 * argument is set. Written from
 * the game's code. */
#include "sdk/sound.h"

extern "C" {

void FUN_001d0344(Unk19347C* self, s32 i, s32* samples) {
    if (self->unk_00) {
        FUN_001d649c(&D_007C92B8, i, samples);
    }
}
}
