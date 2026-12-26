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
 * func_808B900C (inlined into func_808B9094) compares the cue's id with cueId (mm: cueId with the cue's id) and also
 * sets MM3D's unk_3B2. func_808B9524 and func_808B9840: MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take a
 * second argument; func_808B9840 (and func_808B977C, func_808B9CE8, func_808B9E94, func_808B9ED8, func_808B9F10 and
 * func_808B9FD0) end by updating the skeleton (FUN_004cfab0). func_808B9E94 waits 165 frames (mm's 110).
 * The data block is mm's: D_808BC000, func_808BB8D4's two statics' guards (sAccel's first; MM3D builds sVelocity and
 * sAccel on first use, Vec3fCtor), D_808BC004, then sInitChain (not yet from C: DoorWarp1_Init is not ported).
 * MM3D's edits in the NON_MATCHING functions: func_808B90CC scales unk_1D0 by 3 / 2 (30 fps, rounded to an s32), sets
 * PlayState's unk_CD97 and re-inserts both lights with color (0, 180, 180), radius 255; func_808B93A0 reads the choice
 * with Message_GetChoiceIndex(); func_808B958C waits 150 frames for unk_1CA and 180 for unk_1D0 (mm's 100 and 120),
 * with 30 fps gravity, and clears play->unk_C535; func_808B96B0 and func_808B9BE8 grow unk_1C4 by 2 * 2 / 3 instead
 * of mm's unk_1C6/unk_1C8 steps, and wait for skelAnime's animation to end before starting animation 2 at 1.5 times
 * speed; func_808B977C and func_808B9FD0 play 0x100027C at the player's position (FUN_00226094, mm's AudioSfx_PlaySfx
 * of NA_SE_EV_LINK_WARP); func_808B9CE8 plays NA_SE_EV_WARP_HOLE first; func_808B9F10 waits 30 frames (mm's 20) and
 * returns at once while unk_203 is set; func_808B9FD0 waits 75 frames (mm's 50) and also starts skelAnime's
 * animation 3, its last frame read through skelAnime2; func_808BB8D4's sparkles live 41 or 12 frames (mm's 27 and 8)
 * and the test is `arg2 > 1` (mm's `>= 2`). The draw functions, DoorWarp1_Init and DoorWarp1_Destroy are MM3D's own
 * (models, a second skeleton) and are not ported yet; func_808BA550 is not ported either.
 * NA_SE_EV_BOSS_WARP_HOLE and NA_SE_EV_LINK_WARP are MM3D's ids with SFX_FLAG folded in (mm passes the id - SFX_FLAG).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Door_Warp1/z_door_warp1.h"
#include "game/actors/Dm_Hina/z_dm_hina.h"

extern "C" {

s16 D_808BC000;
f32 D_808BC004;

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
#ifdef NON_MATCHING
// 14 words off: 0.0f and 0.25f are kept in s18 and s16 by the game, the other way round here.
void func_808BB8D4(DoorWarp1* self, PlayState* play, s32 arg2) {
    static Vec3fCtor sVelocity(0.0f, 0.05f, 0.0f);
    static Vec3fCtor sAccel(0.0f, 0.25f, 0.0f);
    Vec3f pos;
    Color_RGBA8 primColor;
    Color_RGBA8 envColor;
    s32 i;
    s32 rand;
    s16 scale;
    s32 life;

    for (i = 0; i < arg2; i++) {
        rand = (Rand_ZeroOne() * 0x10000);

        pos.x = (-Math_SinS(rand - 0x8000) * 35.0f) + self->dyna.actor.world.pos.x;
        CopyF32(&pos.y, &self->dyna.actor.world.pos.y);
        pos.z = (Math_CosS(rand - 0x8000) * 35.0f) + self->dyna.actor.world.pos.z;

        primColor.r = 255;
        primColor.g = 255;
        primColor.b = 255;
        envColor.r = 200;
        envColor.g = 200;
        envColor.b = 255;

        sVelocity.z = 0.0f;
        sVelocity.x = 0.0f;
        sAccel.y = 0.25f;

        scale = (Rand_ZeroOne() * 1000.0f) + 800.0f;

        life = 41;
        if (arg2 > 1) {
            life = 12;
            sAccel.y = 1.8f;
            sVelocity.x = -Math_SinS(rand - 0x8000) * 5.0f;
            sVelocity.z = Math_CosS(rand - 0x8000) * 5.0f;
        }
        EffectSsKirakira_SpawnDispersed(play, &pos, &sVelocity, &sAccel, &primColor, &envColor, scale, life);
    }
}
#endif
static s32 func_808B900C(DoorWarp1* self, PlayState* play) {
    s32 cueChannel;
    u8 ret = false;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_569)) {
        cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_569);

        if (play->csCtx.actorCues[cueChannel]->id != self->cueId) {
            self->cueId = play->csCtx.actorCues[cueChannel]->id;
            if (play->csCtx.actorCues[cueChannel]->id == 2) {
                self->unk_3B2 = true;
                ret = true;
            }
        }
    }

    return ret;
}

void func_808B9094(DoorWarp1* self, PlayState* play) {
    if (func_808B900C(self, play)) {
        DoorWarp1_SetupAction(self, func_808B90CC);
    }
}

#ifdef NON_MATCHING
// 17 words off: register allocation (sp2E and play in r6/r5, the other way round here; the lights' last
// two arguments stored with strd) and the PlayState flag stored before the 1 is loaded.
void func_808B90CC(DoorWarp1* self, PlayState* play) {
    s32 pad[2];
    s16 sp2E = 0;
    f32 phi_f0 = 0.0f;

    if (play->sceneNum == SCENE_MITURIN) {
        sp2E = -10;
        phi_f0 = -5.0f;
    } else if (play->sceneNum == SCENE_HAKUGIN) {
        sp2E = -20;
    } else if (play->sceneNum == SCENE_SEA) {
        sp2E = -20;
    }

    Math_SmoothStepToF(&self->unk_1AC, 40.0f, 0.5f, 1.2f + phi_f0, 0.01f);
    Math_SmoothStepToF(&self->unk_1A4, 0.0f, 0.5f, 12.0f, 0.1f);
    if ((self->unk_1A4 < 460.0f) && (self->unk_1A4 > 100.0f)) {
        func_808BB8D4(self, play, 6);
    }

    if (self->unk_1A4 < 0.1f) {
        self->unk_1D0 = (s32)((sp2E + 30) * 3.0f / 2.0f + 0.5f);
        self->unk_1D4 = 0;
        DoorWarp1_SetupAction(self, func_808B921C);
        play->unk_CD97 = true;
        Lights_PointNoGlowSetInfo(&self->unk_1E0, self->dyna.actor.world.pos.x, self->dyna.actor.world.pos.y,
                                  self->dyna.actor.world.pos.z, 0, 180, 180, 255, 8);
        self->unk_1DC = FUN_001e77c4(play, &play->lightCtx, &self->unk_1E0);
        Lights_PointNoGlowSetInfo(&self->unk_1F4, self->dyna.actor.world.pos.x, self->dyna.actor.world.pos.y,
                                  self->dyna.actor.world.pos.z, 0, 180, 180, 255, 8);
        self->unk_1F0 = FUN_001e77c4(play, &play->lightCtx, &self->unk_1F4);
    }

    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_WARP_HOLE_ENERGY);
}
#endif

#ifdef NON_MATCHING
// 6 words off: the copied floats go through r2 and the 1 through r1 in the game, the other way round here.
void func_808B93A0(DoorWarp1* self, PlayState* play) {
    s32 pad;
    Player* player = GET_PLAYER(play);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_CHOICE) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        if (Message_GetChoiceIndex() == 0) {
            Audio_PlaySfx_MessageDecide();
            Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_9);
            CopyF32(&player->unk_3A0.x, &self->dyna.actor.world.pos.x);
            CopyF32(&player->unk_3A0.z, &self->dyna.actor.world.pos.z);
            self->unk_1CA = 1;
            DoorWarp1_SetupAction(self, func_808B9524);
        } else {
            Audio_PlaySfx_MessageCancel();
            Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_END);
            DoorWarp1_SetupAction(self, func_808B94A4);
        }
    }
    func_808BB8D4(self, play, 1);
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_BOSS_WARP_HOLE);
}
#endif

#ifdef NON_MATCHING
// 12 words off: register allocation only (self and play in r5 and r4, r4 and r5 here).
void func_808B94A4(DoorWarp1* self, PlayState* play) {
    if (!func_808B866C(self, play) && (CutsceneManager_GetCurrentCsId() != play->playerCsIds[PLAYER_CS_ID_SONG_WARP])) {
        DoorWarp1_SetupAction(self, func_808B921C);
    }
    func_808BB8D4(self, play, 1);
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_BOSS_WARP_HOLE);
}
#endif

void func_808B9524(DoorWarp1* self, PlayState* play) {
    if (!CutsceneManager_IsNext(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_ENTRANCE], 0)) {
        CutsceneManager_Queue(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_ENTRANCE], 1);
    } else {
        CutsceneManager_Start(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_ENTRANCE], NULL);
        DoorWarp1_SetupAction(self, func_808B958C);
    }
}

#ifdef NON_MATCHING
// 18 words off: register allocation only (self, play and the player in r6, r4 and r5; r5, r6 and r4
// here).
void func_808B958C(DoorWarp1* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    func_808BB8D4(self, play, 1);

    if (self->unk_1CA > 150) {
        if (player->actor.velocity.y < (10.0f * 2.0f / 3.0f)) {
            player->actor.gravity = 0.1f * 2.0f / 3.0f;
        } else {
            player->actor.gravity = 0.0f;
        }
    } else {
        self->unk_1CA++;
    }

    self->unk_1D0++;
    if ((self->unk_1D0 > 180) && (gCommonData.nextCutsceneIndex == 0xFFEF)) {
        func_808BA10C(self, play);
        play->transitionType = TRANS_TYPE_FADE_WHITE;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
    }

    Math_SmoothStepToF(&self->unk_1A8, 6.0f, 0.2f, 0.02f, 0.01f);
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_LINK_WARP);
}
#endif

#ifdef NON_MATCHING
// 3 words off: the game loads the next action before it stores skelAnime.unk_89 (1 in r1), this reuses r0.
void func_808B96B0(DoorWarp1* self, PlayState* play) {
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_WARP_HOLE);
    Math_SmoothStepToF(&self->unk_1B0, 255.0f, 0.4f, 10.0f, 0.01f);
    Math_SmoothStepToF(&self->unk_1B4, 255.0f, 0.4f, 10.0f, 0.01f);

    if (self->unk_1C4 < 100.0f) {
        self->unk_1C4 += 2.0f * 2.0f / 3.0f;
    }

    if (FUN_004cfab0(&self->skelAnime)) {
        self->unk_1B0 = 255.0f;
        self->unk_1B4 = 255.0f;
        FUN_0046bf8c(&self->skelAnime, DOORWARP1_ANIM_2, 1.0f, 0.0f, FUN_00240c08(&self->skelAnime, DOORWARP1_ANIM_2),
                     ANIMMODE_LOOP, 0.0f);
        self->skelAnime.unk_3C.playSpeed = 1.5f;
        self->skelAnime.unk_89 = true;
        DoorWarp1_SetupAction(self, func_808B977C);
    }
}
#endif

#ifdef NON_MATCHING
// 13 words off: play and play + 0x2000 in r5 and r6 (swapped here), and the stores after the copies
// scheduled differently.
void func_808B977C(DoorWarp1* self, PlayState* play) {
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_WARP_HOLE);
    if (func_808B866C(self, play) && !Play_InCsMode(play)) {
        Player* player = GET_PLAYER(play);

        FUN_00226094(&player->actor.world.pos, 0x100027C); // mm: NA_SE_EV_LINK_WARP
        Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_9);
        CopyF32(&player->unk_3A0.x, &self->dyna.actor.world.pos.x);
        CopyF32(&player->unk_3A0.z, &self->dyna.actor.world.pos.z);
        self->unk_1CA = 1;
        DoorWarp1_SetupAction(self, func_808B9840);
    }
    FUN_004cfab0(&self->skelAnime);
}
#endif

void func_808B9840(DoorWarp1* self, PlayState* play) {
    if (!CutsceneManager_IsNext(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_ENTRANCE], 0)) {
        CutsceneManager_Queue(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_ENTRANCE], 1);
    } else {
        CutsceneManager_Start(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_ENTRANCE], NULL);
        DoorWarp1_SetupAction(self, func_808B98A8);
    }
    FUN_004cfab0(&self->skelAnime);
}

#ifdef NON_MATCHING
// 21 words off: the game keeps play in r5 and stores a fresh 1 to unk_202; armcc keeps the 1 of
// skelAnime.unk_89 in r5 (one word shorter).
void func_808B9BE8(DoorWarp1* self, PlayState* play) {
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_WARP_HOLE);
    Math_SmoothStepToF(&self->unk_1B0, 255.0f, 0.2f, 2.0f, 0.1f);
    Math_SmoothStepToF(&self->unk_1B4, 255.0f, 0.2f, 2.0f, 0.1f);
    if (self->unk_1C4 < 10.0f) {
        self->unk_1C4 += 2.0f * 2.0f / 3.0f;
    }

    if (FUN_004cfab0(&self->skelAnime)) {
        self->dyna.actor.parent = NULL;
        FUN_0046bf8c(&self->skelAnime, DOORWARP1_ANIM_2, 1.0f, 0.0f, FUN_00240c08(&self->skelAnime, DOORWARP1_ANIM_2),
                     ANIMMODE_LOOP, 0.0f);
        self->skelAnime.unk_3C.playSpeed = 1.5f;
        self->skelAnime.unk_89 = true;
        if (DoorWarp1_GetRemains(self, play) != DOORWARP1_REMAINS_NONE) {
            self->unk_202 = 1;
            DoorWarp1_SetupAction(self, func_808B9CE8);
        } else {
            DoorWarp1_SetupAction(self, func_808B9F10);
        }
    }
}
#endif

#ifdef NON_MATCHING
// 9 words off: register allocation only (the scene id and the remains byte in r2/r1, swapped here).
void func_808B9CE8(DoorWarp1* self, PlayState* play) {
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_WARP_HOLE);
    if (self->unk_203 != 0) {
        return;
    }

    if (!Actor_HasParent(&self->dyna.actor, play)) {
        Actor_OfferGetItem(&self->dyna.actor, play,
                           (DoorWarp1_GetRemains(self, play) - DOORWARP1_REMAINS_ODOLWA) + GI_REMAINS_ODOLWA, 30.0f,
                           80.0f);
    } else {
        switch (play->sceneNum) {
            case SCENE_MITURIN_BS:
                gCommonData.save.unk_EA8[0] =
                    (gCommonData.save.unk_EA8[0] & 0xFFFFFF00) | (((u8)gCommonData.save.unk_EA8[1]) & 0xFF);
                break;

            case SCENE_HAKUGIN_BS:
                gCommonData.save.unk_EA8[0] =
                    (gCommonData.save.unk_EA8[0] & 0xFFFF00FF) | ((((u8)gCommonData.save.unk_EA8[1]) & 0xFF) << 8);
                break;

            case SCENE_INISIE_BS:
                gCommonData.save.unk_EA8[0] =
                    (gCommonData.save.unk_EA8[0] & 0xFF00FFFF) | ((((u8)gCommonData.save.unk_EA8[1]) & 0xFF) << 0x10);
                break;

            case SCENE_SEA_BS:
                gCommonData.save.unk_EA8[0] =
                    (gCommonData.save.unk_EA8[0] & 0x00FFFFFF) | ((((u8)gCommonData.save.unk_EA8[1]) & 0xFF) << 0x18);
                break;

            default:
                break;
        }

        gCommonData.save.unk_EA8[1] =
            (gCommonData.save.unk_EA8[1] & 0xFFFFFF00) | ((((u8)gCommonData.save.unk_EA8[1]) + 1) & 0xFF);
        Item_Give(play, (DoorWarp1_GetRemains(self, play) - DOORWARP1_REMAINS_ODOLWA) + ITEM_REMAINS_ODOLWA);
        DoorWarp1_SetupAction(self, func_808B9E94);
    }
    FUN_004cfab0(&self->skelAnime);
}
#endif

void func_808B9E94(DoorWarp1* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) {
        self->unk_1CE = 165;
        DoorWarp1_SetupAction(self, func_808B9ED8);
    }
    FUN_004cfab0(&self->skelAnime);
}

void func_808B9ED8(DoorWarp1* self, PlayState* play) {
    self->unk_1CE--;
    if (self->unk_1CE <= 0) {
        func_808BA10C(self, play);
    }
    FUN_004cfab0(&self->skelAnime);
}

#ifdef NON_MATCHING
// 34 words off: the game keeps self + 0x300 in r5 for unk_203 and unk_1CA and play + 0x2000 in r7
// (two more registers saved); the inlined func_808B866C loads the player's y first.
void func_808B9F10(DoorWarp1* self, PlayState* play) {
    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_WARP_HOLE);
    if (self->unk_203 != 0) {
        return;
    }
    if (func_808B866C(self, play) && !Play_InCsMode(play) && (self->unk_203 == 0)) {
        Player* player = GET_PLAYER(play);

        Interface_SetHudVisibility(HUD_VISIBILITY_NONE);
        Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_9);
        CopyF32(&player->unk_3A0.x, &self->dyna.actor.world.pos.x);
        CopyF32(&player->unk_3A0.z, &self->dyna.actor.world.pos.z);
        self->unk_1CA = 30;
        DoorWarp1_SetupAction(self, func_808B9FD0);
    }
    FUN_004cfab0(&self->skelAnime);
}
#endif

#ifdef NON_MATCHING
// 11 words off: register allocation (self + 0x300 and the player in r6/r5, swapped here).
void func_808B9FD0(DoorWarp1* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->unk_1CA != 0) {
        self->unk_1CA--;
    } else if (!CutsceneManager_IsNext(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_ENTRANCE], 0)) {
        CutsceneManager_Queue(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_ENTRANCE], 1);
    } else {
        CutsceneManager_Start(play->playerCsIds[PLAYER_CS_ID_WARP_PAD_ENTRANCE], NULL);
        FUN_00226094(&player->actor.world.pos, 0x100027C); // mm: NA_SE_EV_LINK_WARP
        Animation_ChangeImpl(&self->skelAnime2, gWarpCrystalAnim, 1.0f,
                             FUN_00240c08(&self->skelAnime2, gWarpCrystalAnim),
                             FUN_00240c08(&self->skelAnime2, gWarpCrystalAnim), ANIMMODE_ONCE, 40.0f, ANIMTAPER_ACCEL);
        self->unk_1CA = 75;
        FUN_0046bf8c(&self->skelAnime, DOORWARP1_ANIM_3, 1.0f, 0.0f, FUN_00240c08(&self->skelAnime2, DOORWARP1_ANIM_3),
                     ANIMMODE_ONCE, 0.0f);
        self->skelAnime.unk_89 = false;
        CopyF32(&D_808BC004, &player->actor.world.pos.y);
        DoorWarp1_SetupAction(self, func_808BA550);
        return;
    }
    FUN_004cfab0(&self->skelAnime);
}
#endif
}
