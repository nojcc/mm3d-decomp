/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_camera.c.
 * Camera_SetViewParam and Camera_CalcAtForNormal1 in their own unit: defining them in z_camera.cpp reschedules the
 * functions already matched there. Camera_SetViewParam's Vec3f copies go through core registers, and eye is copied from
 * eyeNext after it (0x21B580). Camera_CalcAtForNormal1 keeps &camera->at in a local `at` (formed at 0x2F1824, used at
 * 0x2F1928), as mm's Camera_CalcAtDefault does; the x and z of the position the collision test starts from are copied
 * through core registers (0x2F18C4, 0x2F18D0).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// 11 words off: the game forms &camera->eye before it writes eyeNext (0x21B568), and the copies use other registers.
s32 Camera_SetViewParam(Camera* camera, s32 viewFlag, void* param) {
    if (param != NULL) {
        switch (viewFlag) {
            case CAM_VIEW_AT:
                camera->viewFlags &= ~(CAM_VIEW_TARGET_POS | CAM_VIEW_TARGET | CAM_VIEW_AT);
                CopyVec3f(&camera->at, (Vec3f*)param);
                break;

            case CAM_VIEW_TARGET_POS:
                camera->viewFlags &= ~(CAM_VIEW_TARGET_POS | CAM_VIEW_TARGET | CAM_VIEW_AT);
                CopyVec3f(&camera->targetPosRot.pos, (Vec3f*)param);
                break;

            case CAM_VIEW_TARGET:
                camera->viewFlags &= ~(CAM_VIEW_TARGET_POS | CAM_VIEW_TARGET | CAM_VIEW_AT);
                camera->target = (struct Actor*)param;
                break;

            case CAM_VIEW_EYE:
                camera->eyeNext.x = ((Vec3f*)param)->x;
                camera->eyeNext.y = ((Vec3f*)param)->y;
                CopyF32(&camera->eyeNext.z, &((Vec3f*)param)->z);
                CopyVec3f(&camera->eye, &camera->eyeNext);
                break;

            case CAM_VIEW_UP:
                CopyVec3f(&camera->up, (Vec3f*)param);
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

s32 Camera_CalcAtForNormal1(Camera* camera, VecGeo* arg1, f32 yOffset, f32 forwardDist) {
    Vec3f* at = &camera->at;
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

    Camera_ScaledStepToCeilVec3f(&atTarget, at, camera->atLerpStepScale, camera->atLerpStepScale, 0.2f);

    return 1;
}
}
