/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_play.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d; MM3D's
 * SCREEN_WIDTH and SCREEN_HEIGHT are its own (include/z3Dgfx.h); Play_SetCameraFov's empty `if (1) {}`
 * is left out; Play_CreateSubCamera's NUM_CAMS is CAMERA_COUNT here (include/z3Dcamera.h). */
#include "global.h"

extern "C" {

s16 Play_GetOriginalSceneId(s16 sceneId) {
    // Inverted Stone Tower Temple -> Stone Tower Temple
    if (sceneId == SCENE_INISIE_R) {
        return SCENE_INISIE_N;
    }

    // Purified Southern Swamp -> Poisoned Sothern Swamp
    if (sceneId == SCENE_20SICHITAI2) {
        return SCENE_20SICHITAI;
    }

    // Spring Mountain Village -> Winter Mountain Village
    if (sceneId == SCENE_10YUKIYAMANOMURA2) {
        return SCENE_10YUKIYAMANOMURA;
    }

    // Spring Goron Village -> Winter Goron Village
    if (sceneId == SCENE_11GORONNOSATO2) {
        return SCENE_11GORONNOSATO;
    }

    // Spring Path to Goron Village -> Winter Path to Goron Village
    if (sceneId == SCENE_17SETUGEN2) {
        return SCENE_17SETUGEN;
    }

    // Inverted Stone Tower -> Stone Tower
    if (sceneId == SCENE_F41) {
        return SCENE_F40;
    }

    return sceneId;
}

bool Play_InCsMode(PlayState* self) {
    return (self->csCtx.state != CS_STATE_IDLE) || Player_InCsMode(self);
}

void Play_GetScreenPos(PlayState* self, Vec3f* worldPos, Vec3f* screenPos) {
    f32 invW;

    // screenPos temporarily stores the projectedPos
    Actor_GetProjectedPos(self, worldPos, screenPos, &invW);

    screenPos->x = (SCREEN_WIDTH / 2) + (screenPos->x * invW * (SCREEN_WIDTH / 2));
    screenPos->y = (SCREEN_HEIGHT / 2) - (screenPos->y * invW * (SCREEN_HEIGHT / 2));
}

s32 Play_SetCameraFov(PlayState* self, s16 camId, f32 fov) {
    s32 successfullySet = Camera_SetViewParam(self->cameraPtrs[camId], CAM_VIEW_FOV, &fov) & 1;

    return successfullySet;
}

void Play_ClearCamera(PlayState* self, s16 camId) {
    s16 camIdx = (camId == CAM_ID_NONE) ? self->activeCamId : camId;

    if (self->cameraPtrs[camIdx] != NULL) {
        Camera_ChangeStatus(self->cameraPtrs[camIdx], CAM_STATUS_INACTIVE);
        self->cameraPtrs[camIdx] = NULL;
    }
}

s16 Play_CreateSubCamera(PlayState* self) {
    s16 subCamId;

    for (subCamId = CAM_ID_SUB_FIRST; subCamId < CAMERA_COUNT; subCamId++) {
        if (self->cameraPtrs[subCamId] == NULL) {
            break;
        }
    }

    // if no subCameras available
    if (subCamId == CAMERA_COUNT) {
        return CAM_ID_NONE;
    }

    self->cameraPtrs[subCamId] = &self->subCameras[subCamId - CAM_ID_SUB_FIRST];
    Camera_Init(self->cameraPtrs[subCamId], &self->view, &self->colCtx, self);
    self->cameraPtrs[subCamId]->camId = subCamId;

    return subCamId;
}

void Play_FillScreen(PlayState* self, s16 fillScreenOn, u8 red, u8 green, u8 blue, u8 alpha) {
    R_PLAY_FILL_SCREEN_ON = fillScreenOn;
    R_PLAY_FILL_SCREEN_R = red;
    R_PLAY_FILL_SCREEN_G = green;
    R_PLAY_FILL_SCREEN_B = blue;
    R_PLAY_FILL_SCREEN_ALPHA = alpha;
}
}
