/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_camera.c.
 * Function bodies unchanged but for Camera_AddQuake's y, an s32 in MM3D (it is narrowed at the call), and
 * Camera_ScaledStepToCeilF, which in MM3D first limits stepScale to 1.0f, and Camera_CalcDefaultPitch, which in MM3D
 * takes a fifth argument that, when set, steps the pitch as if it were decreasing. Camera_fabsf and Camera_SetStateFlag
 * are static: MM3D inlines them and has no copy of its own. Camera_CalcAtForScreen keeps &camera->at in a local `at`,
 * as mm's other Camera_CalcAt functions do, and clamps atTarget.y with the comparison reversed (Grezzo's: greater
 * than the floor height plus 10, keep it). Camera_ChangeSettingFlags (NON_MATCHING) rejects settings >= 99, MM3D's
 * CAM_SET_MAX; func_800DF498 and Camera_UnsetStateFlag are static (MM3D inlines them). Camera_GetInputDirYaw,
 * FUN_0061bb7c (mm's Camera_GetCamDirPitch) and Camera_GetCamDirYaw inline Camera_GetInputDir and Camera_GetCamDir,
 * which are static here; Camera_SetTargetActor is unchanged. */
#include "global.h"

extern "C" {

#define RELOAD_PARAMS(camera) ((camera->animState == 0) || (camera->animState == 10) || (camera->animState == 20))

static f32 Camera_fabsf(f32 f) {
    return ABS(f);
}

static s16 Camera_SetStateFlag(Camera* camera, s16 flags) {
    camera->stateFlags |= flags;
    return camera->stateFlags;
}

s32 func_800CB950(Camera* camera) {
    if (camera->focalActor == &GET_PLAYER(camera->play)->actor) {
        return ((Camera_fabsf(camera->focalActorPosRot.pos.y - camera->focalActorFloorHeight)) < 11.0f) ||
               (camera->focalActor->gravity > -0.1f) ||
               (((Player*)camera->focalActor)->stateFlags1 & PLAYER_STATE1_200000);
    } else {
        return true;
    }
}

f32 Camera_ScaledStepToCeilF(f32 target, f32 cur, f32 stepScale, f32 minDiff) {
    f32 diff = target - cur;
    f32 step;

    if (stepScale > 1.0f) {
        stepScale = 1.0f;
    }
    step = diff * stepScale;
    return (Camera_fabsf(diff) >= minDiff) ? cur + step : target;
}

f32 Camera_CalcSlopeYAdj(Vec3f* floorNorm, s16 playerYRot, s16 eyeAtYaw, f32 adjAmt) {
    f32 tmp;
    VecGeo floorNormGeo;

    floorNormGeo = OLib_Vec3fToVecGeo(floorNorm);
    tmp = Math_CosS(floorNormGeo.pitch) * Math_CosS(playerYRot - floorNormGeo.yaw);
    return (Camera_fabsf(tmp) * adjAmt) * Math_CosS(playerYRot - eyeAtYaw);
}

void func_800E0348(Camera* camera) {
    if (!RELOAD_PARAMS(camera)) {
        camera->animState = 999;
        Camera_SetStateFlag(camera, CAM_STATE_10 | CAM_STATE_4 | CAM_STATE_2 | CAM_STATE_CHECK_WATER);
    } else {
        camera->animState = 666;
    }
}

s16 Camera_SetFinishedFlag(Camera* camera) {
    Camera_SetStateFlag(camera, CAM_STATE_3);
    if ((camera->camId == CAM_ID_MAIN) && (camera->play->activeCamId != CAM_ID_MAIN)) {
        Camera_SetStateFlag(GET_ACTIVE_CAM(camera->play), CAM_STATE_3);
        return camera->play->activeCamId;
    } else {
        return camera->camId;
    }
}

#ifdef NON_MATCHING
// 26 words off: armcc inlines Camera_ScaledStepToCeilS, which the game calls (a tail call), even with this
// function defined first.
s16 Camera_CalcDefaultPitch(Camera* camera, s16 pitch, s16 flatSurfacePitchTarget, s16 slopePitchAdj, s32 arg4) {
    f32 attenuation;
    f32 pitchStepScale;
    f32 t;
    s16 slopePitchAdjAttenuated;
    s16 pitchMag = ABS(pitch);
    s16 pitchTarget;

    // if slopePitchAdj is positive, then it is attenuated by a factor of Math_CosS(slopePitchAdj)
    slopePitchAdjAttenuated =
        (slopePitchAdj > 0) ? TRUNCF_BINANG(Math_CosS(slopePitchAdj) * slopePitchAdj) : slopePitchAdj;
    pitchTarget = flatSurfacePitchTarget - slopePitchAdjAttenuated;

    if (arg4 || (ABS(pitchTarget) < pitchMag)) {
        // pitch is decreasing
        pitchStepScale = (1.0f / camera->pitchUpdateRateInv) * 3.0f;
    } else {
        // pitch is increasing
        t = pitchMag * (1.0f / DEG_TO_BINANG(79.655f));
        attenuation =
            Camera_QuadraticAttenuation(0.8f, 1.0f - t); // attenuation starts above pitch = 0xB54 (16 degrees)
        pitchStepScale = (1.0f / camera->pitchUpdateRateInv) * attenuation;
    }

    return Camera_ScaledStepToCeilS(pitchTarget, pitch, pitchStepScale, 5);
}
#endif

s16 Camera_ScaledStepToCeilS(s16 target, s16 cur, f32 stepScale, s16 minDiff) {
    s16 diff = target - cur;
    s16 step = diff * stepScale + 0.5f;

    return (ABS(diff) >= minDiff) ? cur + step : target;
}

f32 Camera_GetFloorYLayer(Camera* camera, Vec3f* norm, Vec3f* pos, s32* bgId) {
    CollisionPoly* floorPoly;
    CollisionContext* colCtx = &camera->play->colCtx;
    f32 floorY;

    if (camera->focalActor != NULL) {
        floorY = BgCheck_EntityRaycastFloor5_3(camera->play, &camera->play->colCtx, &floorPoly, bgId,
                                               camera->focalActor, pos);
    } else {
        floorY = BgCheck_CameraRaycastFloor2(colCtx, &floorPoly, bgId, pos);
    }

    if ((floorY == BGCHECK_Y_MIN) ||
        ((camera->focalActorFloorHeight < floorY) && !(COLPOLY_GET_NORMAL(floorPoly->normal.y) > 0.5f))) {
        // no floor, or player is below the floor and floor is not considered steep
        norm->x = 0.0f;
        norm->y = 1.0f;
        norm->z = 0.0f;
        floorY = BGCHECK_Y_MIN;
    } else {
        norm->x = COLPOLY_GET_NORMAL(floorPoly->normal.x);
        norm->y = COLPOLY_GET_NORMAL(floorPoly->normal.y);
        norm->z = COLPOLY_GET_NORMAL(floorPoly->normal.z);
    }

    return floorY;
}

s32 Camera_CheckValidMode(Camera* camera, s16 mode) {
    if (camera->stateFlags & CAM_STATE_DISABLE_MODE_CHANGE) {
        return 0;
    } else if (!(sCameraSettings[camera->setting].validModes & (1 << mode))) {
        return 0;
    } else if (mode == camera->mode) {
        return -1;
    } else {
        return mode | 0x80000000;
    }
}

#ifdef NON_MATCHING
// Camera_ChangeSettingFlags: 29 words off. The game compares the settings' priorities as (flags << 28), as if they
// were a 4-bit field, where armcc masks them with 0xF; the registers that follow differ.
static s16 Camera_UnsetStateFlag(Camera* camera, s16 flags) {
    camera->stateFlags &= ~flags;
    return camera->stateFlags;
}

static s32 func_800DF498(Camera* camera) {
    Camera_SetStateFlag(camera, CAM_STATE_3 | CAM_STATE_2); // CAM_STATE_3 is set only immediately to be unset
    Camera_UnsetStateFlag(camera, CAM_STATE_12 | CAM_STATE_3);
    return true;
}

s16 Camera_ChangeSettingFlags(Camera* camera, s16 setting, s16 flags) {
    // Reject settings change based on priority
    if ((camera->behaviorFlags & CAM_BEHAVIOR_SETTING_USE_PRIORITY) &&
        ((sCameraSettings[camera->setting].flags & 0xF) >= (sCameraSettings[setting].flags & 0xF))) {
        camera->behaviorFlags |= CAM_BEHAVIOR_SETTING_2;
        if (!(flags & CAM_CHANGE_SETTING_1)) {
            camera->behaviorFlags |= CAM_BEHAVIOR_SETTING_USE_PRIORITY;
        }
        return -2;
    }

    // Reject settings change based on NONE setting
    if (setting == CAM_SET_NONE) {
        return 0;
    }

    // Reject settings change based on an invalid setting
    if (setting >= CAM_SET_MAX) {
        return -99;
    }

    // Reject settings change based on setting already set (and flags)
    if ((setting == camera->setting) && !(flags & CAM_CHANGE_SETTING_0)) {
        camera->behaviorFlags |= CAM_BEHAVIOR_SETTING_2;
        if (!(flags & CAM_CHANGE_SETTING_1)) {
            camera->behaviorFlags |= CAM_BEHAVIOR_SETTING_USE_PRIORITY;
        }
        return -1;
    }

    camera->behaviorFlags |= CAM_BEHAVIOR_SETTING_2;

    if (!(flags & CAM_CHANGE_SETTING_1)) {
        camera->behaviorFlags |= CAM_BEHAVIOR_SETTING_USE_PRIORITY;
    }

    func_800DF498(camera);

    if (!(sCameraSettings[camera->setting].flags & 0x40000000)) {
        camera->prevSetting = camera->setting;
    }

    if (flags & CAM_CHANGE_SETTING_3) {
        camera->bgCamIndex = camera->prevBgCamDataId;
        camera->prevBgCamDataId = -1;
    } else if (!(flags & CAM_CHANGE_SETTING_2)) {
        if (!(sCameraSettings[camera->setting].flags & 0x40000000)) {
            camera->prevBgCamDataId = camera->bgCamIndex;
        }
        camera->bgCamIndex = -1;
    }

    camera->setting = setting;

    if (Camera_ChangeModeFlags(camera, camera->mode, true) >= 0) {
        Camera_ResetActionFuncState(camera, camera->mode);
    }

    return setting;
}
#endif

s32 Camera_ChangeSetting(Camera* camera, s16 setting) {
    s32 settingChangeSuccessful = Camera_ChangeSettingFlags(camera, setting, 0);

    if (settingChangeSuccessful >= 0) {
        camera->bgCamIndex = -1;
    }
    return settingChangeSuccessful;
}

#ifdef NON_MATCHING
// Camera_ChangeActorCsCamIndex: 1 word off. MM3D loads sGlobalCamDataSettingsPtr 8 bytes from this file's data base
// (0x667848), which an extern can't reproduce.
extern s16* sGlobalCamDataSettingsPtr; // 0x00667850

static s16 Camera_GetBgCamOrActorCsCamSetting(Camera* camera, u32 camDataId) {
    if (camDataId & CAM_DATA_IS_BG) {
        return BgCheck_GetBgCamSettingImpl(&camera->play->colCtx, camDataId & ~CAM_DATA_IS_BG, BGCHECK_SCENE);
    } else {
        return Play_GetActorCsCamSetting(camera->play, camDataId);
    }
}

s32 Camera_ChangeActorCsCamIndex(Camera* camera, s32 bgCamIndex) {
    s16 setting;

    if ((bgCamIndex == -1) || (bgCamIndex == camera->bgCamIndex)) {
        camera->behaviorFlags |= CAM_BEHAVIOR_BGCAM_2;
        return -1;
    }

    if (bgCamIndex < 0) {
        setting = sGlobalCamDataSettingsPtr[bgCamIndex];
    } else if (!(camera->behaviorFlags & CAM_BEHAVIOR_BGCAM_2)) {
        setting = Camera_GetBgCamOrActorCsCamSetting(camera, bgCamIndex);
    } else {
        return -1;
    }

    camera->behaviorFlags |= CAM_BEHAVIOR_BGCAM_2;

    // Sets camera setting based on bg/scene data
    if ((Camera_ChangeSettingFlags(camera, setting, CAM_CHANGE_SETTING_2 | CAM_CHANGE_SETTING_0) >= 0) ||
        (sCameraSettings[camera->setting].flags & 0x80000000)) {
        camera->bgCamIndex = bgCamIndex;
        camera->behaviorFlags |= CAM_BEHAVIOR_BGCAM_1;
        Camera_ResetActionFuncState(camera, camera->mode);
    }

    return bgCamIndex | 0x80000000;
}
#endif

s32 Camera_AddQuake(Camera* camera, s32 arg1, s32 y, s32 countdown) {
    s16 quakeIndex = Quake_Request(camera, QUAKE_TYPE_3);

    if (quakeIndex == 0) {
        return false;
    }

    Quake_SetSpeed(quakeIndex, 25000);
    Quake_SetPerturbations(quakeIndex, y, 0, 0, 0);
    Quake_SetDuration(quakeIndex, countdown);
    return true;
}

s32 Camera_CalcAtForScreen(Camera* camera, VecGeo* eyeAtDir, f32 yOffset, f32* focalActorPosY, f32 deltaYMax) {
    f32 deltaY;
    Vec3f focalActorAtOffsetTarget;
    Vec3f atTarget;
    s32 pad;
    f32 clampedDeltaY;
    f32 clampedAbsScreenY;
    s16 absScreenPosY;
    s16 screenPosY;
    Vec3f* at = &camera->at;
    PosRot* focalActorPosRot = &camera->focalActorPosRot;
    f32 focalActorHeight = Camera_GetFocalActorHeight(camera);

    focalActorAtOffsetTarget.y = focalActorHeight + yOffset;
    focalActorAtOffsetTarget.x = 0.0f;
    focalActorAtOffsetTarget.z = 0.0f;

    Actor_GetScreenPos(camera->play, camera->focalActor, &absScreenPosY, &screenPosY);
    screenPosY -= SCREEN_HEIGHT / 2;
    absScreenPosY = ABS(screenPosY);

    // result unused
    clampedAbsScreenY = OLib_ClampMaxDist(absScreenPosY / (f32)(SCREEN_HEIGHT / 2), 1.0f);

    deltaY = focalActorPosRot->pos.y - *focalActorPosY;
    clampedDeltaY = OLib_ClampMaxDist(deltaY, deltaYMax);

    if (absScreenPosY > (SCREEN_HEIGHT / 4)) {
        absScreenPosY = SCREEN_HEIGHT / 4;
    }

    clampedAbsScreenY = OLib_ClampMaxDist(absScreenPosY / (f32)(SCREEN_HEIGHT / 4), 1.0f);

    focalActorAtOffsetTarget.y -= clampedDeltaY * clampedAbsScreenY * clampedAbsScreenY;
    Camera_ScaledStepToCeilVec3f(&focalActorAtOffsetTarget, &camera->focalActorAtOffset, camera->xzOffsetUpdateRate,
                                 camera->yOffsetUpdateRate, 0.1f);

    atTarget.x = focalActorPosRot->pos.x + camera->focalActorAtOffset.x;
    atTarget.y = focalActorPosRot->pos.y + camera->focalActorAtOffset.y;
    atTarget.z = focalActorPosRot->pos.z + camera->focalActorAtOffset.z;
    atTarget.y =
        (atTarget.y > camera->focalActorFloorHeight + 10.0f) ? atTarget.y : camera->focalActorFloorHeight + 10.0f;

    Camera_ScaledStepToCeilVec3f(&atTarget, at, camera->atLerpStepScale, camera->atLerpStepScale, 0.1f);

    return 1;
}

#ifdef NON_MATCHING
// Scheduling: the game builds camera + 0x100 in r2 and moves status into r0 before the store; armcc stores through r0
// and moves it after.
s32 Camera_ChangeStatus(Camera* camera, s16 status) {
    camera->status = status;
    return camera->status;
}
#endif

static Vec3s Camera_GetInputDir(Camera* camera) {
    return camera->inputDir;
}

s16 Camera_GetInputDirYaw(Camera* camera) {
    Vec3s dir = Camera_GetInputDir(camera);

    return dir.y;
}

static Vec3s Camera_GetCamDir(Camera* camera) {
    return camera->camDir;
}

s16 FUN_0061bb7c(Camera* camera) {
    Vec3s camDir = Camera_GetCamDir(camera);

    return camDir.x;
}

s16 Camera_GetCamDirYaw(Camera* camera) {
    Vec3s camDir = Camera_GetCamDir(camera);

    return camDir.y;
}

void Camera_SetTargetActor(Camera* camera, Actor* actor) {
    camera->target = actor;
    camera->animState = 20;
}
}
