/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_lib.c.
 * Math_SmoothStepToF, in its own unit so the matched functions in z_lib.cpp are left alone.
 * MM3D scales fraction, step and minStep by 2/3 for 30 frames a second, and when the
 * remaining distance is under 1e-5 the step is the whole distance. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 34 off, two short. The 2/3 scale and the 1e-5 snap are the game's constants; the small-step
// stores and the abs compare are scheduled differently, and the inner stepSize < minStep test is gone.
f32 Math_SmoothStepToF(f32* pValue, f32 target, f32 fraction, f32 step, f32 minStep) {
    f32 stepSize;
    f32 diff;

    if (*pValue != target) {
        diff = target - *pValue;
        fraction = fraction * 2.0f / 3.0f;
        step = step * 2.0f / 3.0f;
        minStep = minStep * 2.0f / 3.0f;

        if (fabsf(diff) < 1e-5f) {
            stepSize = diff;
        } else {
            stepSize = diff * fraction;
        }

        if ((stepSize >= minStep) || (stepSize <= -minStep)) {
            if (stepSize > step) {
                stepSize = step;
            }

            if (stepSize < -step) {
                stepSize = -step;
            }

            *pValue += stepSize;
        } else {
            if (stepSize > 0) {
                if (stepSize < minStep) {
                    *pValue += minStep;

                    if (target < *pValue) {
                        *pValue = target;
                    }
                }
            } else {
                if (-minStep < stepSize) {
                    *pValue += -minStep;

                    if (*pValue < target) {
                        *pValue = target;
                    }
                }
            }
        }
    }

    return fabsf(target - *pValue);
}
#endif
}
