/* armcc 5.04 b82 matched TU. */
/* FUN_0023cbac (0x23CBAC): steps a value by two thirds of a step until it has passed a target; returns whether it has.
 * Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_0023cbac(f32* pValue, f32 target, f32 step) {
    f32 prev = *pValue;

    *pValue += step * 2.0f * (1.0f / 3.0f);
    if ((*pValue - target) * (prev - target) <= 0.0f) {
        *pValue = target;
        return true;
    }
    return false;
}
}
