/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_camera.c: Camera_ClampDist2. MM3D's:
 * - the ratio is divided once, before the timer is tested, also where it is not used (0x43D58C, 0x43D598);
 * - the least distance is 120, mm's 80 (0x43D6D8);
 * - the rate is stored again whether or not it was under 10 (0x43D5D8, 0x43D5E0);
 * - the last test compares dist with maxDist, mm maxDist with dist (0x43D650). */
#include "global.h"

extern "C" {

f32 Camera_ClampDist2(Camera* camera, f32 dist, f32 minDist, f32 maxDist, s16 timer) {
    f32 distTarget;
    f32 distRatio = dist / maxDist;

    if (timer == 0) {
        distTarget = ((maxDist * 0.25f) > 120.0f) ? maxDist * 0.25f : 120.0f;

        camera->rUpdateRateInv = Camera_ScaledStepToCeilF(1000.0f, camera->rUpdateRateInv, 0.5f, 0.1f);
    } else if (distRatio > 1.2f) {
        distTarget = maxDist;

        camera->rUpdateRateInv = 20.0f / distRatio;
        camera->rUpdateRateInv = (camera->rUpdateRateInv > 10.0f) ? camera->rUpdateRateInv : 10.0f;
    } else if (dist < minDist) {
        distTarget = minDist;

        camera->rUpdateRateInv = Camera_ScaledStepToCeilF(20.0f, camera->rUpdateRateInv, 0.5f, 0.1f);
    } else if (dist > maxDist) {
        distTarget = maxDist;

        camera->rUpdateRateInv = Camera_ScaledStepToCeilF(20.0f, camera->rUpdateRateInv, 0.5f, 0.1f);
    } else {
        distTarget = dist;

        camera->rUpdateRateInv = Camera_ScaledStepToCeilF(1.0f, camera->rUpdateRateInv, 0.5f, 0.1f);
    }

    return Camera_ScaledStepToCeilF(distTarget, camera->dist, 1.0f / camera->rUpdateRateInv, 0.1f);
}
}
