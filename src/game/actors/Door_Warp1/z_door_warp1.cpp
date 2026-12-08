/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Warp1/z_door_warp1.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits: after each
 * play->transitionType = TRANS_TYPE_FADE_WHITE it also clears play->unk_C535 (as DmTag does), and the test before
 * setting WEEKEVENTREG_ENTERED_WOODFALL_TEMPLE_PRISON is `phi_v0_2 >= 1` (mm's `> 0` gives a strbgt and other
 * registers, 53 words off). Entrances are written as numbers, mm's ENTRANCE() in a comment.
 * func_808B921C: MM3D converts unk_1A8 * 200.0f to unk_203 as an s32 (mm casts to u8, which gives vcvt.u32), and
 * also waits while FUN_002f4990() returns nonzero, after Play_InCsMode. func_808B866C (inlined) tests 50.0f where mm
 * tests 60.0f, compares (player y + 20.0f) > y where mm has y < (player y + 20.0f), and also asks that the player stand
 * on the ground (BGCHECKFLAG_GROUND).
 * func_808B98A8: unk_1CA waits for 150 frames (mm's 100) and the gravity values are 30 fps ones (10.0f * 2 / 3 and
 * 0.1f * 2 / 3); MM3D sets one light, unk_1E0, at the player's position + 10 with color (120, 180, 180), radius 255 and
 * a last argument of 8 (mm sets unk_1E0 to (235, 255, 255) and unk_1F4 at the player's position - 10), and it ends by
 * updating the skeleton (FUN_004cfab0).
 * DoorWarp1_Update: unk_1C4 is a float in MM3D (mm's s16).
 * NA_SE_EV_BOSS_WARP_HOLE and NA_SE_EV_LINK_WARP are MM3D's ids with SFX_FLAG folded in (mm passes the id - SFX_FLAG).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Door_Warp1/z_door_warp1.h"
#include "game/actors/Dm_Hina/z_dm_hina.h"

extern "C" {

void func_808BA10C(DoorWarp1* self, PlayState* play) {
    s32 phi_v0_2;
    u8 phi_a0;
    s32 phi_v0_3;

    if ((play->sceneNum == SCENE_MITURIN_BS) || (play->sceneNum == SCENE_HAKUGIN_BS) ||
        (play->sceneNum == SCENE_INISIE_BS) || (play->sceneNum == SCENE_SEA_BS)) {
        gDungeonBossWarpSceneId = play->sceneNum;
        if (play->sceneNum == SCENE_MITURIN_BS) {
            phi_v0_2 = 0;
        } else if (play->sceneNum == SCENE_HAKUGIN_BS) {
            phi_v0_2 = 1;
        } else if (play->sceneNum == SCENE_INISIE_BS) {
            phi_v0_2 = 2;
        } else if (play->sceneNum == SCENE_SEA_BS) {
            phi_v0_2 = 3;
        } else {
            phi_v0_2 = 0;
        }

        if (self->unk_202 != 0) {
            if (phi_v0_2 >= 1) {
                SET_WEEKEVENTREG(WEEKEVENTREG_ENTERED_WOODFALL_TEMPLE_PRISON);
            }

            switch (phi_v0_2) {
                case 0:
                    phi_a0 = gCommonData.save.unk_EA8[0] & 0xFF;
                    break;

                case 1:
                    phi_a0 = (gCommonData.save.unk_EA8[0] & 0xFF00) >> 8;
                    break;

                case 2:
                    phi_a0 = (gCommonData.save.unk_EA8[0] & 0xFF0000) >> 0x10;
                    break;

                case 3:
                    phi_a0 = (gCommonData.save.unk_EA8[0] & 0xFF000000) >> 0x18;
                    break;

                default:
                    phi_a0 = 0;
                    break;
            }

            switch (phi_a0) {
                case 0:
                    phi_v0_3 = 10;
                    break;

                case 1:
                    phi_v0_3 = 0;
                    break;

                case 2:
                    phi_v0_3 = 1;
                    break;

                case 3:
                    phi_v0_3 = 2;
                    break;

                default:
                    phi_v0_3 = 10;
                    break;
            }

            play->nextEntrance = 0xCC00; // ENTRANCE(GIANTS_CHAMBER, 0)
            if (phi_v0_3 < 10) {
                gCommonData.nextCutsceneIndex = phi_v0_3 + 0xFFF0;
            }

            play->transitionTrigger = TRANS_TRIGGER_START;
            play->transitionType = TRANS_TYPE_FADE_WHITE;
            play->unk_C535 = 0;
            gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
        } else {
            switch (phi_v0_2) {
                case 0:
                    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_WOODFALL_TEMPLE)) {
                        SET_WEEKEVENTREG(WEEKEVENTREG_ENTERED_WOODFALL_TEMPLE_PRISON);
                        play->nextEntrance = 0x3010; // ENTRANCE(WOODFALL_TEMPLE, 1)
                        play->transitionTrigger = TRANS_TRIGGER_START;
                        play->transitionType = TRANS_TYPE_FADE_WHITE;
                        play->unk_C535 = 0;
                        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    } else {
                        play->nextEntrance = 0x8600; // ENTRANCE(WOODFALL, 0)
                        gCommonData.nextCutsceneIndex = 0xFFF0;
                        play->transitionTrigger = TRANS_TRIGGER_START;
                        play->transitionType = TRANS_TYPE_FADE_WHITE;
                        play->unk_C535 = 0;
                        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    }
                    break;

                case 1:
                    SET_WEEKEVENTREG(WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE);
                    play->nextEntrance = 0xAE70; // ENTRANCE(MOUNTAIN_VILLAGE_SPRING, 7)
                    play->transitionTrigger = TRANS_TRIGGER_START;
                    play->transitionType = TRANS_TYPE_FADE_WHITE;
                    play->unk_C535 = 0;
                    gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    break;

                case 3:
                    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE)) {
                        play->nextEntrance = 0x6A90; // ENTRANCE(ZORA_CAPE, 9)
                        gCommonData.nextCutsceneIndex = 0xFFF0;
                        play->transitionTrigger = TRANS_TRIGGER_START;
                        play->transitionType = TRANS_TYPE_FADE_WHITE;
                        play->unk_C535 = 0;
                        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    } else {
                        SET_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE);
                        play->nextEntrance = 0x6A80; // ENTRANCE(ZORA_CAPE, 8)
                        gCommonData.nextCutsceneIndex = 0xFFF0;
                        play->transitionTrigger = TRANS_TRIGGER_START;
                        play->transitionType = TRANS_TYPE_FADE_WHITE;
                        play->unk_C535 = 0;
                        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    }
                    break;

                case 2:
                    SET_WEEKEVENTREG(WEEKEVENTREG_CLEARED_STONE_TOWER_TEMPLE);
                    play->nextEntrance = 0x20F0; // ENTRANCE(IKANA_CANYON, 15)
                    gCommonData.nextCutsceneIndex = 0xFFF2;
                    play->transitionTrigger = TRANS_TRIGGER_START;
                    play->transitionType = TRANS_TYPE_FADE_WHITE;
                    play->unk_C535 = 0;
                    gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    break;
            }
        }
    } else if (DOORWARP1_GET_FF00_1(&self->dyna.actor) != 0xFF) {
        if (DOORWARP1_GET_FF(&self->dyna.actor) == ENDOORWARP1_FF_6) {
            gCommonData.respawnFlag = -2;
        }
        play->nextEntrance = play->setupExitList[DOORWARP1_GET_FF00_3(&self->dyna.actor)];
        Scene_SetExitFade(play);
        play->transitionTrigger = TRANS_TRIGGER_START;
    } else {
        func_80169FDC(play);
    }
}

static void DoorWarp1_SetupAction(DoorWarp1* self, DoorWarp1ActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static s32 func_808B866C(DoorWarp1* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 ret = false;

    if ((fabsf(self->dyna.actor.xzDistToPlayer) < 50.0f) &&
        (((player->actor.world.pos.y - 20.0f) < self->dyna.actor.world.pos.y) &&
         ((player->actor.world.pos.y + 20.0f) > self->dyna.actor.world.pos.y)) &&
        (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        ret = true;
    }
    return ret;
}

void func_808B921C(DoorWarp1* self, PlayState* play) {
    if (self->unk_1D0 != 0) {
        self->unk_1D0--;
        return;
    }

    Math_SmoothStepToF(&self->unk_1A8, 1.0f, 0.2f, 0.05f, 0.01f);
    self->unk_203 = (s32)(self->unk_1A8 * 200.0f);
    if (self->unk_1A8 > 0.8f) {
        func_808BB8D4(self, play, 1);
    }

    if (func_808B866C(self, play) && !Play_InCsMode(play) && !FUN_002f4990()) {
        Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_WAIT);
        Message_StartTextbox(play, 0xF2, &self->dyna.actor);
        DoorWarp1_SetupAction(self, func_808B93A0);
    }

    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_BOSS_WARP_HOLE);
}

void func_808B98A8(DoorWarp1* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->unk_1CA > 150) {
        if (player->actor.velocity.y < (10.0f * 2.0f / 3.0f)) {
            player->actor.gravity = 0.1f * 2.0f / 3.0f;
        } else {
            player->actor.gravity = 0.0f;
        }
    } else {
        self->unk_1CA++;
    }

    Math_SmoothStepToF(&self->unk_1B0, 0.0f, 0.2f, 6.0f, 0.01f);

    self->unk_1D0++;
    if (D_808BC000 < self->unk_1D0) {
        if ((gCommonData.nextCutsceneIndex == 0xFFEF) && (D_808BC000 < self->unk_1D0) &&
            (gCommonData.nextCutsceneIndex == 0xFFEF)) {
            if (DOORWARP1_GET_FF00_1(&self->dyna.actor) != 0xFF) {
                play->nextEntrance = play->setupExitList[DOORWARP1_GET_FF00_3(&self->dyna.actor)];
                Scene_SetExitFade(play);
                play->transitionTrigger = TRANS_TRIGGER_START;
            } else {
                func_80169FDC(play);
            }
        }
    }

    Math_StepToF(&self->unk_1A4, 2.0f, 0.01f);
    Math_StepToF(&self->unk_1A8, 10.0f, 0.02f);
    Lights_PointNoGlowSetInfo(&self->unk_1E0, player->actor.world.pos.x + 10, player->actor.world.pos.y + 10,
                              player->actor.world.pos.z + 10, 120, 180, 180, 255, 8);
    Math_SmoothStepToF(&self->dyna.actor.shape.yOffset, 0.0f, 0.5f, 2.0f, 0.1f);
    FUN_004cfab0(&self->skelAnime);
}

void func_808B9B30(DoorWarp1* self, PlayState* play) {
    if (fabsf(self->dyna.actor.xzDistToPlayer) >= 60.0f) {
        if (DoorWarp1_GetRemains(self, play) != DOORWARP1_REMAINS_NONE) {
            self->unk_1A0 = (DmHina*)Actor_SpawnAsChild(
                &play->actorCtx, &self->dyna.actor, play, ACTOR_DM_HINA, self->dyna.actor.world.pos.x,
                self->dyna.actor.world.pos.y, self->dyna.actor.world.pos.z, 0, 0, 0,
                (DoorWarp1_GetRemains(self, play) - DOORWARP1_REMAINS_ODOLWA) + DMHINA_REMAINS_ODOLWA);
        }
        DoorWarp1_SetupAction(self, func_808B9BE8);
    }
}

void DoorWarp1_Update(Actor* thisx, PlayState* play) {
    DoorWarp1* self = (DoorWarp1*)thisx;

    if (self->unk_203 == 0) {
        self->unk_204 = 1.0f;
    }

    if ((self->unk_1A0 != NULL) && (self->unk_1A0->unk15C != self->unk_204)) {
        CopyF32(&self->unk_1A0->actor.world.pos.y, &self->dyna.actor.world.pos.y);
        CopyF32(&self->unk_1A0->unk158, &self->dyna.actor.world.pos.y);
        CopyF32(&self->unk_1A0->unk15C, &self->unk_204);
    }

    self->actionFunc(self, play);

    if (DOORWARP1_GET_FF(&self->dyna.actor) < ENDOORWARP1_FF_2) {
        Actor_SetScale(&self->dyna.actor, self->unk_1C4 / 100.0f);
    }
}
}
