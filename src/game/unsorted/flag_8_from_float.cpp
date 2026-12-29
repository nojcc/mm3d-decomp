/* armcc 5.04 b82 matched TU. */
/* FUN_0059de18 (0x59DE18): sets bit 8 of the byte at +0x2593 for anything but 0, else clears it. Written from the
 * game's code. */
#include "global.h"
#include "unk_60a214.h"

extern "C" {

void FUN_0059de18(Unk60A214* self, f32 value) {
    if (value != 0.0f) {
        self->unk_2593 |= 8;
    } else {
        self->unk_2593 &= ~8;
    }
}
}
