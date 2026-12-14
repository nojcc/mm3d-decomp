/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_lib.c.
 * Math_Vec3f_StepToXZ, in its own unit so the matched functions in z_lib.cpp are left alone.
 * Math_Vec3f_DistXZAndStore is static here: MM3D inlines it. The remaining-distance test is
 * f2 < 0 (mm tests speed > distance). */
#include "global.h"

extern "C" {

static f32 Math_Vec3f_DistXZAndStore(Vec3f* a, Vec3f* b, f32* dx, f32* dz) {
    *dx = b->x - a->x;
    *dz = b->z - a->z;
    return sqrtf(SQ(*dx) + SQ(*dz));
}

f32 Math_Vec3f_StepToXZ(Vec3f* start, Vec3f* target, f32 speed) {
    f32 sp24;
    f32 sp20;
    f32 f0 = Math_Vec3f_DistXZAndStore(target, start, &sp24, &sp20);
    f32 f2 = f0 - speed;

    if (f2 < 0.0f) {
        f2 = 0.0f;
    }

    if (f2 == 0.0f) {
        f0 = 0.0f;
    } else {
        f0 = f2 / f0;
    }

    start->x = target->x + sp24 * f0;
    start->z = target->z + sp20 * f0;

    return f2;
}
}
