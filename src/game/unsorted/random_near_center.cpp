/* armcc 5.04 b82 matched TU. */
/* FUN_00486dc0 (0x486DC0): a random value from base over range, held within D_006890CC of the centre. Written from the
 * game's code. */
#include "global.h"

extern "C" {

f32 FUN_00486dc0(f32 center, f32 base, f32 range) {
    f32 value = base + Rand_ZeroOne() * range;
    f32 diff = value - center;

    if (((diff >= 0.0f) ? diff : -diff) > D_006890CC) {
        if (diff > 0.0f) {
            value = center + D_006890CC;
        } else {
            value = center - D_006890CC;
        }
    }
    return value;
}
}
