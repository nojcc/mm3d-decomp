/* armcc 5.04 b82 matched TU. */
/* FUN_0012eaa8 (0x12EAA8): moves a value toward a target outside a dead zone, by a rate out of 128. Written from the
 * game's code. */
#include "global.h"

extern "C" {

s16 FUN_0012eaa8(s16 target, s16 value, s16 dead, s16 rate) {
    s16 result = value;
    s32 diff = target - result;

    if (diff < -dead) {
        result += ((diff + dead) * rate) >> 7;
    } else if (diff > dead) {
        result += ((diff - dead) * rate) >> 7;
    }
    return result;
}
}
