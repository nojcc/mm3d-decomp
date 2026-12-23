/* armcc 5.04 b82 matched TU. */
/* FUN_0059de18 (0x59DE18): sets bit 8 of the byte at +0x2593 for anything but 0, else clears it. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk59DE18 {
    /* 0x0000 */ char unk_0000[0x2593];
    /* 0x2593 */ u8 unk_2593;
} Unk59DE18;

extern "C" {

void FUN_0059de18(Unk59DE18* self, f32 value) {
    if (value != 0.0f) {
        self->unk_2593 |= 8;
    } else {
        self->unk_2593 &= ~8;
    }
}
}
