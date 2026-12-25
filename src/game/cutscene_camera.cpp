/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/cutscene_camera.c:
 * CutsceneCamera_Init, CutsceneCamera_Interp_None. MM3D's differences:
 * - CutsceneCamera and its two CutsceneCameraInterp are larger (include/z3Dcutscene.h); the interps are cleared with
 *   their own size, 0xC8.
 * - Grezzo clears cmdIndex before the two timers, and the pending group type is MM3D's CS_CAM_GROUP_PENDING.
 * - CutsceneCamera_Interp_None takes a pointer before the point and one more argument after the interp; it uses
 *   neither. */
#include "global.h"

extern "C" {

extern CutsceneCamera* sCurCsCamera;

s32 CutsceneCamera_Init(Camera* camera, CutsceneCamera* csCamera) {
    csCamera->camera = camera;

    csCamera->cmdIndex = 0;
    csCamera->nextSplineTimer = csCamera->updateSplineTimer = 0;
    csCamera->splineIndex = -1;
    csCamera->splineNeedsInit = true;
    csCamera->state = 0;

    sCurCsCamera = csCamera;

    memset(&csCamera->eyeInterp, 0, sizeof(CutsceneCameraInterp));
    memset(&csCamera->atInterp, 0, sizeof(CutsceneCameraInterp));

    csCamera->eyeInterp.type = csCamera->atInterp.type = CS_CAM_GROUP_PENDING;

    return 1;
}

s16 CutsceneCamera_Interp_None(Vec3f* camPos, f32* camFov, s16* camRoll, void* arg3, CsCmdCamPoint* pointCmd,
                               void* miscCmd, CutsceneCameraInterp* interpState) {
    if (interpState->type != CS_CAM_INTERP_NONE) {
        interpState->type = CS_CAM_INTERP_NONE;
        interpState->waypoint = 0;
        interpState->curFrame = 0;
        interpState->groupCount = 1;
    }

    interpState->curFrame++;

    if (interpState->curFrame >= pointCmd->duration) {
        interpState->type = CS_CAM_GROUP_PENDING;
        return 1;
    }

    return 0;
}
}
