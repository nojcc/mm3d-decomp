/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test7/z_en_test7.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * EnTest7_AddAndChooseFeather takes the PlayState first (MM3D keeps mm's static sFeatherIndex in it). Timers are
 * scaled for 30 frames a second: EnTest7_WarpCsPart5 runs from timer 152 to 158 and divides by 6 (mm's 96 to 100,
 * by 4), EnTest7_ArriveCsPart1 lerps over 60 (mm's 40) and EnTest7_ArriveCsPart3 ends after 135 (mm's 90); the wind
 * capsule turns by 0x1F40 a frame (mm's 0x2EE0) and EnTest7_WarpCsPart5 raises the actor by 100.0f * 2 / 3.
 * EnTest7_WarpCsPart5 also sets a black fill colour (FUN_005e6aec on FUN_00124cc8's object) after the fill screen
 * registers, and clears PlayState.unk_8939 after Play_DisableMotionBlur; neither is in mm.
 * EnTest7_WarpCsWarp's sOwlWarpEntrances has MM3D's spawns 9 for Mountain Village, 7 for Milk Road and 11 for the
 * Southern Swamp (mm's 8, 4 and 10), and it compares and replaces with those spawns; it also clears
 * PlayState.unk_C535 with the transition type. mm's `if (1) {}` (marked FAKE) is left out.
 * EnTest7_UpdateSubCamArrivalCs2 is static: MM3D inlines it. It copies atNext into subCamAt and lerps that toward
 * the camera's at (mm lerps from atNext's fields): the game loads atNext as one Vec3f.
 * EnTest7_ArriveCsPart1 sets the camera's at to the actor's position without mm's + 40.0f on y, and moves on to
 * EnTest7_ArriveCsPart2 without clearing OWL_WARP_FLAGS_DRAW_LENS_FLARE; its sound is MM3D's 0x10001C5.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnTest7_ArriveCsPart2 plays the same 0x10001C5 (mm's NA_SE_PL_WARP_WING_ROLL_2 - SFX_FLAG), sets windCapsule.unk_04
 * to (105 - timer) * 2.0f / 3.0f and moves on after 105 (mm's 70 - timer, after 70), turns the wind capsule by 0x1F40
 * (mm's 0x2EE0), and above 11 sets yScale from xzScale (mm repeats the expression).
 */
#include "game/actors/En_Test7/z_en_test7.h"

extern "C" {

void EnTest7_WarpCsPart5(EnTest7* self, PlayState* play) {
    s32 temp = self->timer - 152;
    f32 lerp = 1.0f - (temp / (f32)(158 - 152));
    Camera* subCam;

    self->windCapsule.xzScale = ((temp * -0.1f) / 6) + 0.1f;
    self->windCapsule.yScale = ((temp * 5.9f) / 6) + 0.1f;
    self->windCapsule.yaw -= 0x1F40;

    self->actor.world.pos.y += 100.0f * 2.0f / 3.0f;

    subCam = Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(play->playerCsIds[PLAYER_CS_ID_SONG_WARP]));
    subCam->focalActor = NULL;

    subCam->eye.x = LERPIMP_ALT(self->subCamEye.x, subCam->eye.x, lerp);
    subCam->eye.y = LERPIMP_ALT(self->subCamEye.y, subCam->eye.y, lerp);
    subCam->eye.z = LERPIMP_ALT(self->subCamEye.z, subCam->eye.z, lerp);

    subCam->fov = LERPIMP_ALT(self->subCamFov, subCam->fov, lerp);

    if (self->timer >= 158) {
        Color_RGBAf color;

        R_PLAY_FILL_SCREEN_ON = true;
        R_PLAY_FILL_SCREEN_R = 255;
        R_PLAY_FILL_SCREEN_G = 255;
        R_PLAY_FILL_SCREEN_B = 255;
        R_PLAY_FILL_SCREEN_ALPHA = 255;
        color.r = 0.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = 1.0f;
        FUN_005e6aec(FUN_00124cc8(), &color);
        play->soaringCsOrSoTCsPlaying = false;
        self->flags &= ~OWL_WARP_FLAGS_DRAW_LENS_FLARE;
        self->actionFunc = EnTest7_WarpCsPart6;
        Play_DisableMotionBlur();
        play->unk_8939 = false;
    }
}

static u16 sOwlWarpEntrances[OCARINA_MODE_WARP_TO_ENTRANCE - OCARINA_MODE_WARP_TO_GREAT_BAY_COAST] = {
    ENTRANCE(GREAT_BAY_COAST, 11),         // OWL_WARP_GREAT_BAY_COAST
    ENTRANCE(ZORA_CAPE, 6),                // OWL_WARP_ZORA_CAPE
    ENTRANCE(SNOWHEAD, 3),                 // OWL_WARP_SNOWHEAD
    ENTRANCE(MOUNTAIN_VILLAGE_WINTER, 9),  // OWL_WARP_MOUNTAIN_VILLAGE
    ENTRANCE(SOUTH_CLOCK_TOWN, 9),         // OWL_WARP_CLOCK_TOWN
    ENTRANCE(MILK_ROAD, 7),                // OWL_WARP_MILK_ROAD
    ENTRANCE(WOODFALL, 4),                 // OWL_WARP_WOODFALL
    ENTRANCE(SOUTHERN_SWAMP_POISONED, 11), // OWL_WARP_SOUTHERN_SWAMP
    ENTRANCE(IKANA_CANYON, 4),             // OWL_WARP_IKANA_CANYON
    ENTRANCE(STONE_TOWER, 3),              // OWL_WARP_STONE_TOWER
};

void EnTest7_WarpCsWarp(EnTest7* self, PlayState* play) {
    Vec3f featherPos;

    Math_Vec3f_Copy(&featherPos, &self->actor.world.pos);

    if (Rand_ZeroOne() < 0.1f) {
        EnTest7_AddAndChooseFeather(play, self->feathers, &featherPos, true);
    }

    self->windCapsule.yaw -= 0x1F40;

    if (play->sceneNum == SCENE_SECOM) {
        play->nextEntrance = ENTRANCE(IKANA_CANYON, 6);
    } else if (OWL_WARP_CS_GET_OCARINA_MODE(&self->actor) == OCARINA_MODE_WARP_TO_ENTRANCE) {
        func_80169F78(play);
        gCommonData.respawn[RESPAWN_MODE_TOP].playerParams =
            PLAYER_PARAMS(gCommonData.respawn[RESPAWN_MODE_TOP].playerParams, PLAYER_START_MODE_OWL);
        gCommonData.respawnFlag = -6;
    } else {
        play->nextEntrance =
            sOwlWarpEntrances[OWL_WARP_CS_GET_OCARINA_MODE(&self->actor) - OCARINA_MODE_WARP_TO_GREAT_BAY_COAST];
        if ((play->nextEntrance == ENTRANCE(SOUTHERN_SWAMP_POISONED, 11)) &&
            CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_WOODFALL_TEMPLE)) {
            play->nextEntrance = ENTRANCE(SOUTHERN_SWAMP_CLEARED, 11);
        } else if ((play->nextEntrance == ENTRANCE(MOUNTAIN_VILLAGE_WINTER, 9)) &&
                   CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE)) {
            play->nextEntrance = ENTRANCE(MOUNTAIN_VILLAGE_SPRING, 9);
        }
    }

    play->transitionTrigger = TRANS_TRIGGER_START;
    play->transitionType = TRANS_TYPE_FADE_BLACK;
    play->unk_C535 = 0;
    gCommonData.seqId = (u8)NA_BGM_DISABLED;
    gCommonData.ambienceId = AMBIENCE_ID_DISABLED;
}

static void EnTest7_UpdateSubCamArrivalCs2(EnTest7* self, PlayState* play, Vec3f* atNext, f32 lerp) {
    Vec3f subCamAt;
    Camera* subCam =
        Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(play->playerCsIds[PLAYER_CS_ID_SONG_WARP]));

    subCam->focalActor = NULL;

    subCamAt = *atNext;
    subCamAt.x = LERPIMP_ALT(subCamAt.x, subCam->at.x, lerp);
    subCamAt.y = LERPIMP_ALT(subCamAt.y, subCam->at.y, lerp);
    subCamAt.z = LERPIMP_ALT(subCamAt.z, subCam->at.z, lerp);

    subCam->at.x = subCamAt.x;
    subCam->at.y = subCamAt.y;
    subCam->at.z = subCamAt.z;
}

void EnTest7_ArriveCsPart1(EnTest7* self, PlayState* play) {
    f32 lerp = (60 - self->timer) / (f32)(60 - 0);
    Camera* subCam;

    self->flags |= OWL_WARP_FLAGS_DRAW_LENS_FLARE;

    self->windCapsule.unk_00 = 11.0f;
    self->windCapsule.xzScale = 0.05f;
    self->windCapsule.yScale = 0.05f;
    self->windCapsule.yaw += 0x1F40;

    self->actor.world.pos.x = LERPIMP_ALT(self->actor.home.pos.x, self->actor.world.pos.x, lerp);
    self->actor.world.pos.y = LERPIMP_ALT(self->actor.home.pos.y, self->actor.world.pos.y, lerp);
    self->actor.world.pos.z = LERPIMP_ALT(self->actor.home.pos.z, self->actor.world.pos.z, lerp);

    subCam = Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(play->playerCsIds[PLAYER_CS_ID_SONG_WARP]));
    EnTest7_UpdateSubCamArrivalCs2(self, play, &self->actor.home.pos, lerp);

    CopyF32(&subCam->at.x, &self->actor.world.pos.x);
    CopyF32(&subCam->at.y, &self->actor.world.pos.y);
    CopyF32(&subCam->at.z, &self->actor.world.pos.z);

    Actor_PlaySfx_Flagged(&self->actor, NA_SE_PL_WARP_WING_ROLL_2);
    if (self->timer >= 60) {
        self->actionFunc = EnTest7_ArriveCsPart2;
    }
}

void EnTest7_ArriveCsPart3(EnTest7* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->timer > 135) {
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        player->stateFlags1 &= ~PLAYER_STATE1_20000000;
        Actor_Kill(&self->actor);
    }
}

void EnTest7_ArriveCsPart2(EnTest7* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Player* player2 = GET_PLAYER(play);
    Vec3f featherPos;

    Actor_PlaySfx_Flagged(&self->actor, NA_SE_PL_WARP_WING_ROLL_2);

    CopyF32(&featherPos.x, &self->actor.world.pos.x);
    CopyF32(&featherPos.y, &self->actor.world.pos.y);
    CopyF32(&featherPos.z, &self->actor.world.pos.z);

    EnTest7_AddAndChooseFeather(play, self->feathers, &featherPos, true);
    EnTest7_AddAndChooseFeather(play, self->feathers, &featherPos, true);

    self->windCapsule.unk_04 = (105 - self->timer) * 2.0f / 3.0f;
    if (self->timer > 105) {
        self->actionFunc = EnTest7_ArriveCsPart3;
    }

    if (self->windCapsule.unk_04 > 11.0f) {
        f32 temp = self->windCapsule.unk_04 - 11.0f;

        self->windCapsule.xzScale = ((-0.35f * temp) / 19.0f) + 0.4f;
        self->windCapsule.yScale = self->windCapsule.xzScale;
        self->windCapsule.yaw += 0x1F40;
    } else {
        player2->actor.draw = self->playerDrawFunc;
        self->windCapsule.unk_00 = self->windCapsule.unk_04;
        self->windCapsule.xzScale = ((self->windCapsule.unk_04 * -0.29999998f) / 11.0f) + 0.7f;
        self->windCapsule.yScale = ((self->windCapsule.unk_04 * -0.29999998f) / 11.0f) + 0.7f;
        player->stateFlags2 &= ~PLAYER_STATE2_20000000;
    }
}
}
