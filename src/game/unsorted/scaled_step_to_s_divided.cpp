/* armcc 5.04 b82 matched TU. */
/* FUN_0023d64c (0x23D64C): steps an angle toward a target by the difference over a divisor, up to a limit. It follows
 * mm's Math_ScaledStepToS (zeldaret/mm, CC0-1.0, src/code/z_lib.c), whose frame rate factor is 1.0f here; the game
 * multiplies by it (0x23D6D8). Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_0023d64c(s16* pValue, s16 target, s16 step, s32 divisor) {
    if (step != 0) {
        f32 updateScale = 1.0f;
        f32 diff = (target - *pValue) / divisor;

        if (diff < 0.0f) {
            if (diff > -step) {
                step = diff;
            } else {
                step = -step;
            }
        } else if (diff < step) {
            step = diff;
        }

        *pValue += TRUNCF_BINANG(step * updateScale);

        if (((s16)(*pValue - target) * step) >= 0) {
            *pValue = target;
            return true;
        }
    } else if (target == *pValue) {
        return true;
    }

    return false;
}
}
