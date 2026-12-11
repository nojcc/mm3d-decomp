/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_lib.c.
 * Math_StepToF in its own unit. The step is scaled by 2/3 for 30 frames a second: step * 2.0f / 3.0f,
 * which armcc's fast floating-point mode builds as a multiply by 2 and then by 1/3, as the game does. */
#include "global.h"

extern "C" {

s32 Math_StepToF(f32* pValue, f32 target, f32 step) {
    if (step != 0.0f) {
        if (target < *pValue) {
            step = -step;
        }
        step = step * 2.0f / 3.0f;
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
}
