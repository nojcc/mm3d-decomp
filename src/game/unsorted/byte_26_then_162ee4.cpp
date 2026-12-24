/* armcc 5.04 b82 matched TU. */
/* FUN_00193494 (0x193494): stores its second argument in the byte at +0x26, then calls FUN_00162ee4 with D_007C92B8.
 * Written from the game's code. */
#include "sdk/sound.h"

extern "C" {

void FUN_00193494(Unk19347C* self, s32 mode) {
    self->unk_26 = mode;
    FUN_00162ee4(&D_007C92B8, mode);
}
}
