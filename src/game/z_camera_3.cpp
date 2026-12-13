/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_camera.c.
 * Camera_CalcAtDefault in its own unit: z_camera.cpp has statics.
 * Camera_CalcAtDefault does not match yet (NON_MATCHING). */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 20 off, two short. The at pointer and floorNorm are not both live: armcc keeps eyeAtDir in r8 and at in r6,
// and rebuilds floorNorm at the call. The game keeps eyeAtDir in r9, at in r8 and floorNorm in r6, and the
// offset's x is stored apart from y and z.
s32 Camera_CalcAtDefault(Camera* camera, VecGeo* eyeAtDir, f32 yOffset, s16 calcSlope) {
    Vec3f* at = &camera->at;
    Vec3f focalActorAtOffsetTarget;
    Vec3f atTarget;
    PosRot* focalActorPosRot = &camera->focalActorPosRot;
    f32 focalActorHeight = Camera_GetFocalActorHeight(camera);

    focalActorAtOffsetTarget.y = focalActorHeight + yOffset;
    focalActorAtOffsetTarget.x = 0.0f;
    focalActorAtOffsetTarget.z = 0.0f;

    if (calcSlope) {
        focalActorAtOffsetTarget.y -= OLib_ClampMaxDist(
            Camera_CalcSlopeYAdj(&camera->floorNorm, focalActorPosRot->rot.y, eyeAtDir->yaw, 25.0f), focalActorHeight);
    }

    Camera_ScaledStepToCeilVec3f(&focalActorAtOffsetTarget, &camera->focalActorAtOffset, camera->xzOffsetUpdateRate,
                                 camera->yOffsetUpdateRate, 0.1f);

    atTarget.x = focalActorPosRot->pos.x + camera->focalActorAtOffset.x;
    atTarget.y = focalActorPosRot->pos.y + camera->focalActorAtOffset.y;
    atTarget.z = focalActorPosRot->pos.z + camera->focalActorAtOffset.z;

    if (atTarget.y < (camera->focalActorFloorHeight + 10.0f)) {
        atTarget.y = camera->focalActorFloorHeight + 10.0f;
    }

    Camera_ScaledStepToCeilVec3f(&atTarget, at, camera->atLerpStepScale, camera->atLerpStepScale, 0.2f);

    return 1;
}
#endif
}
