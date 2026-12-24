/* armcc 5.04 b82 matched TU. */
/* FUN_005a4478 (0x5A4478): adds to a number that wraps at a count, for a step of either sign. Written from the
 * game's code. */
#include "global.h"

extern "C" {

s32 FUN_005a4478(s32 value, s32 count, s32 step) {
    if (step == 0) {
        return value;
    }
    if (step > 0) {
        return (value + step) % count;
    }
    return (count - -step % count + value) % count;
}
}
