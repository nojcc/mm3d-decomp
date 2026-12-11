/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_lib.c.
 * Math_StepToF in its own unit. The step is scaled by 2/3 for 30 frames a second, as two
 * multiplies: 2.0f / 3.0f in one expression folds to one constant. */
#include "global.h"

extern "C" {

s32 Math_StepToF(f32* pValue, f32 target, f32 step) {
    if (step != 0.0f) {
        if (target < *pValue) {
            step = -step;
        }
        step *= 2.0f;
        step *= 1.0f / 3.0f;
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
