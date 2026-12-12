/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_camera.c.
 * Camera_SetViewParam in its own unit: defining it in z_camera.cpp reschedules the functions already matched
 * there. A Vec3f assigned from param is three word copies; the eye's z is the one of those six that the game
 * copies through a core register on the way into eyeNext, and eye is then copied from eyeNext the same way.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 13 words off, three short. The switch, the flag clears and the pool match. Copying eye from eyeNext forwards
// the y still in s0 and the z still in r2; the game reloads all three from eyeNext through core registers.
s32 Camera_SetViewParam(Camera* camera, s32 viewFlag, void* param) {
    Vec3f* vec;

    if (param != NULL) {
        switch (viewFlag) {
            case CAM_VIEW_AT:
                camera->viewFlags &= ~(CAM_VIEW_TARGET_POS | CAM_VIEW_TARGET | CAM_VIEW_AT);
                vec = (Vec3f*)param;
                CopyF32(&camera->at.x, &vec->x);
                CopyF32(&camera->at.y, &vec->y);
                CopyF32(&camera->at.z, &vec->z);
                break;

            case CAM_VIEW_TARGET_POS:
                camera->viewFlags &= ~(CAM_VIEW_TARGET_POS | CAM_VIEW_TARGET | CAM_VIEW_AT);
                vec = (Vec3f*)param;
                CopyF32(&camera->targetPosRot.pos.x, &vec->x);
                CopyF32(&camera->targetPosRot.pos.y, &vec->y);
                CopyF32(&camera->targetPosRot.pos.z, &vec->z);
                break;

            case CAM_VIEW_TARGET:
                camera->viewFlags &= ~(CAM_VIEW_TARGET_POS | CAM_VIEW_TARGET | CAM_VIEW_AT);
                camera->target = (struct Actor*)param;
                break;

            case CAM_VIEW_EYE:
                vec = (Vec3f*)param;
                camera->eyeNext.x = vec->x;
                camera->eyeNext.y = vec->y;
                CopyF32(&camera->eyeNext.z, &vec->z);
                CopyF32(&camera->eye.x, &camera->eyeNext.x);
                CopyF32(&camera->eye.y, &camera->eyeNext.y);
                CopyF32(&camera->eye.z, &camera->eyeNext.z);
                break;

            case CAM_VIEW_UP:
                vec = (Vec3f*)param;
                CopyF32(&camera->up.x, &vec->x);
                CopyF32(&camera->up.y, &vec->y);
                CopyF32(&camera->up.z, &vec->z);
                break;

            case CAM_VIEW_ROLL:
                camera->roll = CAM_DEG_TO_BINANG(*(f32*)param);
                break;

            case CAM_VIEW_FOV:
                CopyF32(&camera->fov, (f32*)param);
                break;

            default:
                return false;
        }
        camera->viewFlags |= viewFlag;
    } else {
        return false;
    }
    return true;
}
#endif

#ifdef NON_MATCHING
// 12 words off, one short. &camera->at is recomputed at the second step; the game keeps it in r6 from the prologue,
// and the frame is 36 bytes where the game's is 40.
s32 Camera_CalcAtForNormal1(Camera* camera, VecGeo* arg1, f32 yOffset, f32 forwardDist) {
    PosRot* focalActorPosRot = &camera->focalActorPosRot;
    Vec3f focalActorAtOffsetTarget;
    Vec3f atTarget;
    Vec3f collisionFromPos;
    s32 pad;
    f32 focalActorHeight = Camera_GetFocalActorHeight(camera);

    focalActorAtOffsetTarget.x = Math_SinS(focalActorPosRot->rot.y) * forwardDist;
    focalActorAtOffsetTarget.z = Math_CosS(focalActorPosRot->rot.y) * forwardDist;
    focalActorAtOffsetTarget.y = focalActorHeight + yOffset;

    Camera_ScaledStepToCeilVec3f(&focalActorAtOffsetTarget, &camera->focalActorAtOffset, camera->xzOffsetUpdateRate,
                                 camera->yOffsetUpdateRate, 0.1f);

    atTarget.x = focalActorPosRot->pos.x + camera->focalActorAtOffset.x;
    atTarget.y = focalActorPosRot->pos.y + camera->focalActorAtOffset.y;
    atTarget.z = focalActorPosRot->pos.z + camera->focalActorAtOffset.z;

    CopyF32(&collisionFromPos.x, &focalActorPosRot->pos.x);
    collisionFromPos.y = atTarget.y;
    CopyF32(&collisionFromPos.z, &focalActorPosRot->pos.z);

    if (Camera_BgCheck(camera, &collisionFromPos, &atTarget)) {
        atTarget.x -= camera->focalActorAtOffset.x - (atTarget.x - collisionFromPos.x);
        atTarget.z -= camera->focalActorAtOffset.z - (atTarget.z - collisionFromPos.z);
    }

    Camera_ScaledStepToCeilVec3f(&atTarget, &camera->at, camera->atLerpStepScale, camera->atLerpStepScale, 0.2f);

    return 1;
}
#endif
}
