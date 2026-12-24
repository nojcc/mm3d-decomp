/* armcc 5.04 b82 matched TU. */
/* FUN_00130c10 (0x130C10): sets the float at +0x3C of an entry FUN_0017bfa4 gives, not below 0. Written from the
 * game's code. */
#include "global.h"
#include "unk_17bfa4entry.h"

extern "C" {

void FUN_00130c10(Unk17BFA4Entry* self, f32 value) {
    if (value < 0.0f) {
        value = 0.0f;
    }
    self->unk_3C = value;
}
}
