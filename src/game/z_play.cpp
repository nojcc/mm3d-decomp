/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_play.c. Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d; MM3D's
 * SCREEN_WIDTH and SCREEN_HEIGHT are its own (include/z3Dgfx.h); Play_SetCameraFov's empty `if (1) {}` is left out;
 * Play_CreateSubCamera's NUM_CAMS is CAMERA_COUNT here (include/z3Dcamera.h). sPlayerCsIdToCsCamId is placed at its
 * address (symbols/data.csv). func_80169EFC keeps the void-respawn flags, and for SCENE_SECOM sets nextEntrance to
 * 0x2060 and respawnFlag to -7 (mm's ENTRANCE(IKANA_CANYON, 6) and the same -7, in the function before this one).
 * It sets nextTransitionType for the four LAST scenes, and it does not call mm's func_80169ECC. Play_GetCamera is
 * unchanged; FrameAdvance_IsEnabled tests the u16 at PlayState +0xAAC (unk_0AAC) where mm tests frameAdvCtx.enabled.
 * Play_SetMotionBlurAlpha adds 20 to the alpha and caps it at 255 in an s32 (MM3D's; the compare is signed), and
 * Play_EnableMotionBlur sets the alpha through it (inlined) where mm stores it directly; Play_DisableMotionBlur and
 * Play_GetActorCsCamSetting are unchanged. Play_SaveCycleSceneFlags is mm's, with Play_GetOriginalSceneId inlined
 * into it; gCommonData.cycleSceneFlags is at 0x13764 of CommonData (include/z3Dsave.h).
 * Play_CopyCamera calls FUN_00199f90 (mm's Camera_Copy), the function after it; armlink's --branchnop made the tail
 * call a NOP.
 * FUN_0018efdc has the body of mm's Play_GetActiveCamId. FUN_001ef428 is mm's Play_DisableMotionBlurPriority; it clears
 * the register 0x1EF074 sets, SREG(93). */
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

void Play_SaveCycleSceneFlags(PlayState* self) {
    CycleSceneFlags* cycleSceneFlags;

    cycleSceneFlags = &gCommonData.cycleSceneFlags[Play_GetOriginalSceneId(self->sceneNum)];
    cycleSceneFlags->chest = self->actorCtx.sceneFlags.chest;
    cycleSceneFlags->switch0 = self->actorCtx.sceneFlags.switches[0];
    cycleSceneFlags->switch1 = self->actorCtx.sceneFlags.switches[1];

    if (self->sceneNum == SCENE_INISIE_R) {
        cycleSceneFlags = &gCommonData.cycleSceneFlags[self->sceneNum];
    }

    cycleSceneFlags->collectible = self->actorCtx.sceneFlags.collectible[0];
    cycleSceneFlags->clearedRoom = self->actorCtx.sceneFlags.clearedRoom;
}

#ifdef NON_MATCHING
// 1 word off: the game compares floorHeight from s16 after saving it there; armcc compares s0. MM3D's matrix has three
// rows, so mm's w-row stores are gone, and yy is stored fifth, where mm's wz store was (chosen because it matches).
f32 Play_GetFloorSurfaceImpl(PlayState* self, MtxF* mtx, CollisionPoly** poly, s32* bgId, Vec3f* pos) {
    f32 floorHeight = FUN_001e0f24(&self->colCtx, poly, bgId, pos);

    if (floorHeight > BGCHECK_Y_MIN) {
        func_800C0094(*poly, pos->x, floorHeight, pos->z, mtx);
    } else {
        mtx->mf[0][1] = 0.0f;
        mtx->mf[2][0] = 0.0f;
        mtx->mf[1][0] = 0.0f;
        mtx->mf[0][0] = 0.0f;
        mtx->mf[1][1] = 1.0f;
        mtx->mf[0][2] = 0.0f;
        mtx->mf[2][2] = 0.0f;
        mtx->mf[1][2] = 0.0f;
        mtx->mf[2][1] = 0.0f;
        CopyF32(&mtx->mf[0][3], &pos->x);
        CopyF32(&mtx->mf[1][3], &pos->y);
        CopyF32(&mtx->mf[2][3], &pos->z);
    }

    return floorHeight;
}
#endif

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

s32 Play_SetCameraAtEyeUp(PlayState* self, s16 camId, Vec3f* at, Vec3f* eye, Vec3f* up) {
    s32 successfullySet = 0;
    s16 camIdx = (camId == CAM_ID_NONE) ? self->activeCamId : camId;
    Camera* camera = self->cameraPtrs[camIdx];

    successfullySet |= Camera_SetViewParam(camera, CAM_VIEW_AT, at);
    successfullySet <<= 1;
    successfullySet |= Camera_SetViewParam(camera, CAM_VIEW_EYE, eye);
    successfullySet <<= 1;
    successfullySet |= Camera_SetViewParam(camera, CAM_VIEW_UP, up);

    camera->dist = Math3D_Vec3f_DistXYZ(at, eye);

    if (camera->focalActor != NULL) {
        camera->focalActorAtOffset.x = at->x - camera->focalActor->world.pos.x;
        camera->focalActorAtOffset.y = at->y - camera->focalActor->world.pos.y;
        camera->focalActorAtOffset.z = at->z - camera->focalActor->world.pos.z;
    } else {
        camera->focalActorAtOffset.x = camera->focalActorAtOffset.y = camera->focalActorAtOffset.z = 0.0f;
    }

    camera->atLerpStepScale = 0.01f;

    return successfullySet;
}

s32 Play_SetCameraAtEye(PlayState* self, s16 camId, Vec3f* at, Vec3f* eye) {
    s32 successfullySet = 0;
    s16 camIdx = (camId == CAM_ID_NONE) ? self->activeCamId : camId;
    Camera* camera = self->cameraPtrs[camIdx];

    successfullySet |= Camera_SetViewParam(camera, CAM_VIEW_AT, at);
    successfullySet <<= 1;
    successfullySet |= Camera_SetViewParam(camera, CAM_VIEW_EYE, eye);

    camera->dist = Math3D_Vec3f_DistXYZ(at, eye);

    if (camera->focalActor != NULL) {
        camera->focalActorAtOffset.x = at->x - camera->focalActor->world.pos.x;
        camera->focalActorAtOffset.y = at->y - camera->focalActor->world.pos.y;
        camera->focalActorAtOffset.z = at->z - camera->focalActor->world.pos.z;
    } else {
        camera->focalActorAtOffset.x = camera->focalActorAtOffset.y = camera->focalActorAtOffset.z = 0.0f;
    }

    camera->atLerpStepScale = 0.01f;

    return successfullySet;
}

s32 Play_SetCameraFov(PlayState* self, s16 camId, f32 fov) {
    s32 successfullySet = Camera_SetViewParam(self->cameraPtrs[camId], CAM_VIEW_FOV, &fov) & 1;

    return successfullySet;
}

s32 Play_ChangeCameraStatus(PlayState* self, s16 camId, s16 status) {
    s16 camIdx = (camId == CAM_ID_NONE) ? self->activeCamId : camId;

    if (status == CAM_STATUS_ACTIVE) {
        self->activeCamId = camIdx;
    }

    return Camera_ChangeStatus(self->cameraPtrs[camIdx], status);
}

#ifdef NON_MATCHING
// 4 words off: the game sets the 1 it returns in r3 before the store and keeps the camera in r0.
s32 Play_SetCameraRoll(PlayState* self, s16 camId, s16 roll) {
    s16 camIdx = (camId == CAM_ID_NONE) ? self->activeCamId : camId;
    Camera* camera = self->cameraPtrs[camIdx];

    camera->roll = roll;

    return 1;
}
#endif

void Play_CopyCamera(PlayState* self, s16 destCamId, s16 srcCamId) {
    s16 srcCamId2 = (srcCamId == CAM_ID_NONE) ? self->activeCamId : srcCamId;
    s16 destCamId1 = (destCamId == CAM_ID_NONE) ? self->activeCamId : destCamId;

    FUN_00199f90(self->cameraPtrs[destCamId1], self->cameraPtrs[srcCamId2]);
}

void Play_ClearCamera(PlayState* self, s16 camId) {
    s16 camIdx = (camId == CAM_ID_NONE) ? self->activeCamId : camId;

    if (self->cameraPtrs[camIdx] != NULL) {
        Camera_ChangeStatus(self->cameraPtrs[camIdx], CAM_STATUS_INACTIVE);
        self->cameraPtrs[camIdx] = NULL;
    }
}

void func_80169AFC(PlayState* self, s16 camId, s16 timer) {
    s16 camIdx = (camId == CAM_ID_NONE) ? self->activeCamId : camId;
    s16 i;

    Play_ClearCamera(self, camIdx);

    for (i = CAM_ID_SUB_FIRST; i < CAMERA_COUNT; i++) {
        if (self->cameraPtrs[i] != NULL) {
            Play_ClearCamera(self, i);
        }
    }

    if (timer <= 0) {
        Play_ChangeCameraStatus(self, CAM_ID_MAIN, CAM_STATUS_ACTIVE);
        self->cameraPtrs[CAM_ID_MAIN]->childCamId = self->cameraPtrs[CAM_ID_MAIN]->doorTimer2 = 0;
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

// A mapping from playerCsIds to sGlobalCamDataSettings indices.
s16 sPlayerCsIdToCsCamId[] = {
    CS_CAM_ID_GLOBAL_ITEM_OCARINA,        // PLAYER_CS_ID_ITEM_OCARINA
    CS_CAM_ID_GLOBAL_ITEM_GET,            // PLAYER_CS_ID_ITEM_GET
    CS_CAM_ID_GLOBAL_ITEM_BOTTLE,         // PLAYER_CS_ID_ITEM_BOTTLE
    CS_CAM_ID_GLOBAL_ITEM_SHOW,           // PLAYER_CS_ID_ITEM_SHOW
    CS_CAM_ID_GLOBAL_WARP_PAD_MOON,       // PLAYER_CS_ID_WARP_PAD_MOON
    CS_CAM_ID_GLOBAL_MASK_TRANSFORMATION, // PLAYER_CS_ID_MASK_TRANSFORMATION
    CS_CAM_ID_GLOBAL_DEATH,               // PLAYER_CS_ID_DEATH
    CS_CAM_ID_GLOBAL_REVIVE,              // PLAYER_CS_ID_REVIVE
    CS_CAM_ID_GLOBAL_SONG_WARP,           // PLAYER_CS_ID_SONG_WARP
    CS_CAM_ID_GLOBAL_WARP_PAD_ENTRANCE,   // PLAYER_CS_ID_WARP_PAD_ENTRANCE
};

// Used by Player
/**
 * Extract the common cutscene ids used by Player from the scene and set the cutscene ids in self->playerCsIds.
 * If a playerCsId is not present in the scene, then that particular id is set to CS_ID_NONE.
 * Otherwise, if there is an CutsceneEntry where csCamId matches the appropriate element of sPlayerCsIdToCsCamId,
 * set the corresponding playerActorCsId (and possibly change its priority for the zeroth one).
 */
void Play_AssignPlayerCsIdsFromScene(PlayState* self, s32 spawnCsId) {
    s32 i;
    s16* curPlayerCsId = self->playerCsIds;
    s16* csCamId = sPlayerCsIdToCsCamId;

    for (i = 0; i < ARRAY_COUNT(self->playerCsIds); i++, curPlayerCsId++, csCamId++) {
        CutsceneEntry* csEntry;
        s32 curCsId;

        *curPlayerCsId = CS_ID_NONE;

        for (curCsId = spawnCsId; curCsId != CS_ID_NONE; curCsId = csEntry->additionalCsId) {
            csEntry = CutsceneManager_GetCutsceneEntry(curCsId);

            if (csEntry->csCamId == *csCamId) {
                if ((csEntry->csCamId == CS_CAM_ID_GLOBAL_ITEM_OCARINA) && (csEntry->priority == 700)) {
                    csEntry->priority = 550;
                }
                *curPlayerCsId = curCsId;
                break;
            }
        }
    }
}

#ifdef NON_MATCHING
// 24 words off, same size: the copied flag words stay in r6 and the 1 in r4, where the game reuses r5 for each
// copied word and keeps the 1 in ip.
void func_80169EFC(PlayState* self) {
    gCommonData.respawn[RESPAWN_MODE_DOWN].tempSwitchFlags = self->actorCtx.sceneFlags.switches[2];
    gCommonData.respawn[RESPAWN_MODE_DOWN].unk_18 = self->actorCtx.sceneFlags.collectible[1];
    gCommonData.respawn[RESPAWN_MODE_DOWN].tempCollectFlags = self->actorCtx.sceneFlags.collectible[2];
    self->nextEntrance = gCommonData.respawn[RESPAWN_MODE_DOWN].entrance;
    gCommonData.respawnFlag = 1;
    if (self->sceneNum == SCENE_SECOM) {
        self->nextEntrance = 0x2060;
        gCommonData.respawnFlag = -7;
    }
    self->transitionTrigger = TRANS_TRIGGER_START;
    self->transitionType = TRANS_TYPE_FADE_BLACK;
    self->unk_C535 = 0;
    if ((self->sceneNum == SCENE_LAST_LINK) || (self->sceneNum == SCENE_LAST_ZORA) ||
        (self->sceneNum == SCENE_LAST_GORON) || (self->sceneNum == SCENE_LAST_DEKU)) {
        gCommonData.nextTransitionType = TRANS_TYPE_FADE_BLACK;
    }
}
#endif

Camera* Play_GetCamera(PlayState* self, s16 camId) {
    s16 camIdx = (camId == CAM_ID_NONE) ? self->activeCamId : camId;

    return self->cameraPtrs[camIdx];
}

s32 FrameAdvance_IsEnabled(PlayState* self) {
    return self->unk_0AAC != false;
}

void Play_SetMotionBlurAlpha(u32 alpha) {
    s32 newAlpha = alpha + 20;

    if (newAlpha > 255) {
        newAlpha = 255;
    }
    R_MOTION_BLUR_ALPHA = newAlpha;
}

void Play_EnableMotionBlur(u32 alpha) {
    Play_SetMotionBlurAlpha(alpha);
    R_MOTION_BLUR_ENABLED = true;
}

void Play_DisableMotionBlur(void) {
    R_MOTION_BLUR_ENABLED = false;
}

void FUN_001ef428(void) {
    R_MOTION_BLUR_PRIORITY_ENABLED = false;
}

u16 Play_GetActorCsCamSetting(PlayState* self, s32 csCamDataIndex) {
    ActorCsCamInfo* actorCsCamList = &self->actorCsCamList[csCamDataIndex];

    return actorCsCamList->setting;
}

s16 FUN_0018efdc(PlayState* play) {
    return play->activeCamId;
}
}
