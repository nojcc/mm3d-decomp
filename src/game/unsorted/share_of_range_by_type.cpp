/* armcc 5.04 b82 matched TU. */
/* FUN_0012e8dc (0x12E8DC): how far a value is through the range its type gives, from 0 to 1. Written from the game's
 * code. */
#include "unk_12e8dc.h"

extern "C" {

f32 FUN_0012e8dc(Unk12E8DC* self, s32 value) {
    f32 v = value;
    s32 range;

    switch (self->type) {
        case 0:
            range = (s16)(self->unk_6 - self->unk_0);
            break;
        case 1:
            range = (s16)(self->unk_8 - self->unk_2);
            break;
        case 2:
            range = 105;
            break;
    }
    if (value == 0) {
        return 0.0f;
    }
    if (range <= value) {
        return 1.0f;
    }
    return v / range;
}
}
