/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_lib.c.
 * Math_ScaledStepToS, in its own unit so the matched functions in z_lib.cpp are left alone.
 * MM3D's: gFramerateDivisorHalf is the constant 1. */
#include "global.h"

extern "C" {

s32 Math_ScaledStepToS(s16* pValue, s16 target, s16 step) {
    f32 f0;

    if (step != 0) {
        f0 = 1.0f;
        if ((s16)(*pValue - target) > 0) {
            step = -step;
        }
        *pValue += TRUNCF_BINANG(step * f0);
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
