/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_lib.c.
 * Math_StepToS, in its own unit so the matched functions in z_lib.cpp are left alone.
 * MM3D scales the step by 2/3 for 30 frames a second, the same rounding as the other actors. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 7 words off. The 2/3 scale is the game's (2.0, 1/3, 0.5, predicated vmlagt/vnmlsle). armcc keeps the
// step in s2 and 2.0 in s3; the game loads 2.0 into s1 and the step into s3. Register allocation.
s32 Math_StepToS(s16* pValue, s16 target, s16 step) {
    if (step != 0) {
        if (target < *pValue) {
            step = -step;
        }

        step = (step > 0) ? (s32)(step * 2.0f / 3.0f + 0.5f) : (s32)(step * 2.0f / 3.0f - 0.5f);
        *pValue += step;

        if (((*pValue - target) * step) >= 0) {
            *pValue = target;
            return true;
        }
    } else if (target == *pValue) {
        return true;
    }

    return false;
}
#endif
}
