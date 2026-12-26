/* armcc 5.04 b82 matched TU. */
/* FUN_00610ab0 (0x610AB0): returns the ratio of the floats at +0x40 and +0x38 while the byte at +0x85 is set, else 1.
 * Written from the game's code. */
#include "grezzo/class_0063bbb4.h"

extern "C" {

f32 FUN_00610ab0(Unk610AB0* self) {
    f32 ratio = 1.0f;

    if (self->unk_85) {
        ratio = self->unk_40 / self->unk_38;
    }
    return ratio;
}
}
