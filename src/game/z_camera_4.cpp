/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_camera.c.
 * Camera_QuadraticAttenuation, in its own unit so Camera_fabsf stays inlined in z_camera.cpp.
 * This file has its own static copy, which MM3D inlines here too. */
#include "global.h"

extern "C" {

static f32 Camera_fabsf(f32 f) {
    return ABS(f);
}

#ifdef NON_MATCHING
// 20 off, same length. x is held in s3 where the game uses s2, so the range test is bgt where the
// game is bcc, and every later multiply follows that swap.
f32 Camera_QuadraticAttenuation(f32 xRange, f32 x) {
    f32 y;
    f32 absX;
    f32 percent40 = 0.4f;
    f32 percent60;
    f32 xQuadratic;
    f32 xMaxQuadratic;

    absX = Camera_fabsf(x);

    if (absX > xRange) {
        y = 1.0f;
    } else {
        percent60 = 1.0f - percent40;

        if (absX < (xRange * percent60)) {
            xQuadratic = SQ(x) * (1.0f - percent40);
            xMaxQuadratic = SQ(xRange * percent60);

            y = xQuadratic / xMaxQuadratic;
        } else {
            xQuadratic = SQ(xRange - absX) * percent40;
            xMaxQuadratic = SQ(0.4f * xRange);

            y = 1.0f - (xQuadratic / xMaxQuadratic);
        }
    }
    return y;
}
#endif
}
