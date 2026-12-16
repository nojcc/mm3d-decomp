/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_camera.c: Camera_ScaledStepToCeilVec3f, unchanged. Its own unit because it calls
 * Camera_ScaledStepToCeilF (z_camera.cpp) out of line. */
#include "global.h"

extern "C" {

void Camera_ScaledStepToCeilVec3f(Vec3f* target, Vec3f* cur, f32 xzStepScale, f32 yStepScale, f32 minDiff) {
    cur->x = Camera_ScaledStepToCeilF(target->x, cur->x, xzStepScale, minDiff);
    cur->y = Camera_ScaledStepToCeilF(target->y, cur->y, yStepScale, minDiff);
    cur->z = Camera_ScaledStepToCeilF(target->z, cur->z, xzStepScale, minDiff);
}
}
