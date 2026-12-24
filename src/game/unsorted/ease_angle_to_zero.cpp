/* armcc 5.04 b82 matched TU. */
/* FUN_0021463c (0x21463C): eases the angle to 0 by a tenth of itself, between 400 and 4000. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_0021463c(s16* angle) {
    s16 step = ABS(*angle) * 100.0f * 0.001f;

    if (step < 400) {
        step = 400;
    } else if (step > 4000) {
        step = 4000;
    }
    Math_ScaledStepToS(angle, 0, step);
}
}
