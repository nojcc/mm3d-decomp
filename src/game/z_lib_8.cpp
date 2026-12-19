/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_lib.c.
 * Math_AsymStepToF, in its own unit so the matched functions in z_lib.cpp are left alone. MM3D picks the step by
 * target - *pValue >= 0.0f (mm: target >= *pValue) and scales it by 2/3 for 30 frames a second after the sign.
 * FUN_00376320 is mm's Rand_S16Offset with base and range scaled by 2/3 and rounded (STEP_30FPS), the per-frame
 * counterpart of z_lib.cpp's FUN_001f7488. */
#include "global.h"

#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {
s32 Math_AsymStepToF(f32* pValue, f32 target, f32 incrStep, f32 decrStep) {
    f32 step = (target - *pValue >= 0.0f) ? incrStep : decrStep;

    if (step != 0.0f) {
        if (target < *pValue) {
            step = -step;
        }
        step = step * 2.0f / 3.0f;

        *pValue += step;

        if (((*pValue - target) * step) >= 0) {
            *pValue = target;
            return 1;
        }
    } else if (target == *pValue) {
        return 1;
    }

    return 0;
}

s16 FUN_00376320(s16 base, s16 range) {
    return (s16)(Rand_ZeroOne() * STEP_30FPS(range)) + STEP_30FPS(base);
}
}
