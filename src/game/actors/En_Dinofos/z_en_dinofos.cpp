/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d;
 * EnDinofos_IsFacingPlayer is static here because MM3D inlines it, and subtracts the sum of
 * the head and body yaw where mm subtracts each in turn (both inlined copies in the game do).
 * EnDinofos_SetupStartBreatheFire is static (MM3D inlines it); its Animation_MorphToPlayOnce is FUN_00515538.
 * EnDinofos_ThawIfFrozen, EnDinofos_SetupDie, EnDinofos_SetupPlayCutscene, EnDinofos_EndCutscene and
 * EnDinofos_SetupIntroCutsceneBeforeFall are static (MM3D inlines them). MM3D's differences from mm:
 * EnDinofos_SetupIdle's actionTimer is mm's Rand_ZeroFloat(20.0f) + 40 times 3.0f / 2.0f, rounded, and idleTimer
 * 45 (mm's 30), for 30 frames a second. EnDinofos_SetupDie sets world.rot.y before speed (mm the other way round).
 * EnDinofos_Die asks FUN_0022dc60 (MM3D's Animation_OnFrame, with its 2/3 step) about frame 20.0f (mm's 26.0f),
 * and adds a test after mm's: on frame 19.0f, with depthInWater between 0.0f and 10.0f (exclusive), it plays sound
 * 0x100025E. EnDinofos_SetupIntroCutsceneBeforeFall's cutsceneTimer is 30 (mm's 20) and its steps are the
 * distances times 1.0f / 30 (mm's 0.05f). EnDinofos_PlayCutscene's subCamEye is declared in the block that uses it.
 * EnDinofos_Slash's frame checks are FUN_0022dc60 (2/3 step) and it reads curFrame through FUN_004d19ec; its
 * EffectBlure_AddSpace is FUN_0045189c. EnDinofos_IntroCutsceneYell plays MM3D's 0x1000762 (mm's
 * NA_SE_EN_RIZA_ATTACK) and inlines EnDinofos_EndCutscene and EnDinofos_SetupIdle.
 * EnDinofos_Walk's footfalls are FUN_0022dc60 (frame, 2/3). EnDinofos_Dodge returns whether it dodged.
 * EnDinofos_DodgeProjectile keeps mm's 0xBB8 and 2.0f steps; its footfalls are FUN_0022dc60 at frames 0 and 5.
 * EnDinofos_ChooseJump inlines the jump setups. The slash sets the speed and the vertical speed before it
 * clears the ground flag; mm clears the flag first. The frame test is FUN_0022dc60 at 2/3.
 * EnDinofos_SetupCircleAroundPlayer's sidestep timer is mm's (s32)Rand_ZeroFloat(10.0f) + 5 times 3.0f / 2.0f,
 * rounded, the sidestep change is FUN_0046bf8c of animation index 12, and the dodge branch sets playSpeed
 * through FUN_004f7144.
 * EnDinofos_IntroCutsceneLandAndBreatheFire reads curFrame through FUN_004d19ec, tests frames 38.0f and 55.0f with
 * FUN_0022dc60 (2/3 step), and keeps the sub camera on the focus for 12 frames (mm's 8). Where mm overrides the light
 * in SCENE_MITURIN only, MM3D switches on four scenes (11, 15, 9 and 10) when no other Dinolfos has, and counts the
 * Dinolfos breathing fire in PlayState.unk_CDEC, as EnDinofos_SetupEndBreatheFire does; its
 * EnDinofos_SetupIntroCutsceneYell is static (MM3D inlines it).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnDinofos_IntroCutsceneFall waits 15 frames (mm's 10; 0x444244, 0x4442C8) and starts the music with FUN_0043f6b4. Its
 * subCamAt starts at subCam->at and steps 20.0f toward world.pos (0x44425C to 0x444280), where mm takes world.pos's x
 * and z. The game keeps at.y in s16 over that call and stores it in subCamAt.y again (0x444284) before the test that
 * sets it: atY and the second store are the game's. EnDinofos_SetupIntroCutsceneLandAndBreatheFire is static (MM3D
 * inlines it) and takes the play state for FUN_0043f6b4 (0x4442D0); its Animation_PlayOnce is FUN_0050f550 (0x4442DC).
 */
#include "game/actors/En_Dinofos/z_en_dinofos.h"

extern "C" {

void EnDinofos_EnableBumperCollision(EnDinofos* self) {
    s32 i;

    if (self->isDodgingGoronPound) {
        for (i = 0; i < DINOFOS_COLLIDER_FIRE_START_INDEX; i++) {
            self->bodyAndFireCollider.elements[i].base.acDmgInfo.dmgFlags |= 0x400;
        }
        self->isDodgingGoronPound = false;
    }
}

void EnDinofos_Idle(EnDinofos* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (self->idleTimer != 0) {
        self->idleTimer--;
    } else if (EnDinofos_IsFacingPlayer(self)) {
        self->actionTimer = 0;
    }

    if (self->actionTimer != 0) {
        self->actionTimer--;
    } else {
        EnDinofos_ChooseAction(self, play);
    }
}

void EnDinofos_TurnToPlayer(EnDinofos* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->targetRotY, 0x400)) {
        EnDinofos_ChooseAction(self, play);
    }
    self->actor.world.rot.y = self->actor.shape.rot.y;
}

void EnDinofos_Recoil(EnDinofos* self, PlayState* play) {
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        EnDinofos_ChooseAction(self, play);
    }
}
void EnDinofos_JumpSlash(EnDinofos* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    self->attackTimer++;
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x1800);

    if ((self->actor.velocity.y < 0.0f) && (self->skelAnime.unk_3C.animation == EN_DINOFOS_ANIM_JUMP)) {
        self->knifeCollider.base.atFlags |= AT_ON;
        self->bodyAndFireCollider.base.acFlags |= AC_ON;
        FUN_0046bf8c(&self->skelAnime, EN_DINOFOS_ANIM_ATTACK, 1.0f, 7.0f, 13.0f, ANIMMODE_ONCE, -2.0f);
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->knifeCollider.base.atFlags &= ~AT_ON;
        EnDinofos_SetupLand(self);
    }
}

static void EnDinofos_SetupStartBreatheFire(EnDinofos* self) {
    FUN_00515538(&self->skelAnime, EN_DINOFOS_ANIM_FIRE_START, -5.0f);
    self->bodyAndFireCollider.base.acFlags |= AC_ON;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnDinofos_StartBreatheFire;
}

#ifdef NON_MATCHING
// 3 words off: in the inlined EnDinofos_IsFacingPlayer the game loads the actor field into r1 and the constant into
// r2; ours swaps them.
void EnDinofos_Land(EnDinofos* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        if ((self->isJumpingBackward == true) && (self->actor.xzDistToPlayer < 280.0f) &&
            EnDinofos_IsFacingPlayer(self) && (Rand_ZeroOne() < 0.6f)) {
            EnDinofos_SetupStartBreatheFire(self);
        } else {
            EnDinofos_ChooseAction(self, play);
        }
    }
}
#endif

static void EnDinofos_SetupEndBreatheFire(EnDinofos* self, PlayState* play) {
    FUN_0050f550(&self->skelAnime, (struct AnimationHeader*)4);
    self->bodyAndFireCollider.base.atFlags &= ~AT_ON;
    if ((play->sceneNum == SCENE_MITURIN) || (play->sceneNum == SCENE_HAKUGIN) || (play->sceneNum == SCENE_RANDOM) ||
        (play->sceneNum == SCENE_LAST_LINK)) {
        play->unk_CDEC--;
        if (play->unk_CDEC <= 0) {
            play->lightSettingOverride = 0xFF;
            play->unk_CDEC = 0;
        }
    }
    self->actionFunc = EnDinofos_EndBreatheFire;
}

void EnDinofos_BreatheFire(EnDinofos* self, PlayState* play) {
    s16 fireRotY = ((s32)Rand_CenteredFloat(0x1000) + self->actor.shape.rot.y) + self->headRotY;
    Vec3f velocity;
    Vec3f accel;
    ColliderJntSphElementDim* dim;
    s32 i;
    s32 end;
    f32 sin;
    f32 cos;
    s32 dimAlphaStep;

    SkelAnime_Update(&self->skelAnime);
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x800);
    sin = Math_SinS(fireRotY);
    cos = Math_CosS(fireRotY);

    dimAlphaStep = 15 - self->attackTimer;
    dimAlphaStep = CLAMP_MIN(dimAlphaStep, 0);

    velocity.x = 11.0f * sin;
    velocity.y = Rand_CenteredFloat(2.0f) + -5.4f;
    velocity.z = 11.0f * cos;
    accel.x = 0.9f * sin;
    accel.y = Rand_CenteredFloat(0.6f) + 1.4f;
    accel.z = 0.9f * cos;
    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_DODO_J_FIRE);
    EffectSsDFire_Spawn(play, &self->bodyPartsPos[DINOFOS_BODYPART_JAW], &velocity, &accel, 30, 22,
                        255 - (dimAlphaStep * 20), 20, 3, 8);

    end = DINOFOS_COLLIDER_FIRE_START_INDEX;
    for (i = ARRAY_COUNT(self->bodyAndFireColliderElements) - DINOFOS_COLLIDER_FIRE_START_INDEX; i > 0; i--) {
        if (self->attackTimer < (45 + -(i * 2))) {
            end = i + DINOFOS_COLLIDER_FIRE_START_INDEX;
            break;
        }
    }

    for (i = DINOFOS_COLLIDER_FIRE_START_INDEX; i < end; i++) {
        dim = &self->bodyAndFireCollider.elements[i].dim;
        fireRotY =
            (s32)(Math_CosF((self->attackTimer + ((i - 5) << 1)) * (M_PIf / 30)) * 0x2C00) + self->actor.shape.rot.y;

        dim->worldSphere.center.x =
            self->bodyPartsPos[DINOFOS_BODYPART_JAW].x + dim->modelSphere.center.z * Math_SinS(fireRotY);
        dim->worldSphere.center.y = self->bodyPartsPos[DINOFOS_BODYPART_JAW].y + dim->modelSphere.center.y;
        dim->worldSphere.center.z =
            self->bodyPartsPos[DINOFOS_BODYPART_JAW].z + dim->modelSphere.center.z * Math_CosS(fireRotY);
    }

    if (self->attackTimer != 0) {
        self->attackTimer--;
    } else {
        EnDinofos_SetupEndBreatheFire(self, play);
    }
}

void EnDinofos_SetupIdle(EnDinofos* self) {
    Animation_MorphToLoop(&self->skelAnime, EN_DINOFOS_ANIM_IDLE, -4.0f);
    self->actionTimer = ((s32)Rand_ZeroFloat(20.0f) + 40) * 3.0f / 2.0f + 0.5f;
    self->idleTimer = 45;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    EnDinofos_EnableBumperCollision(self);
    self->actionFunc = EnDinofos_Idle;
}

static void EnDinofos_ThawIfFrozen(EnDinofos* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->bodyAndFireCollider.base.colMaterial = COL_MATERIAL_HIT0;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, DINOFOS_BODYPART_MAX, 2, 0.3f, 0.2f);
        self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
    }
}

static void EnDinofos_SetupDie(EnDinofos* self) {
    FUN_0050f550(&self->skelAnime, EN_DINOFOS_ANIM_DIE);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_DEAD);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actor.speed = 0.0f;
    self->actionFunc = EnDinofos_Die;
}

static void EnDinofos_SetupPlayCutscene(EnDinofos* self) {
    CutsceneManager_Queue(self->actor.csId, 1);
    self->actionFunc = EnDinofos_PlayCutscene;
}

void EnDinofos_Stunned(EnDinofos* self, PlayState* play) {
    if (self->stunTimer != 0) {
        self->stunTimer--;
    }

    if (self->stunTimer == 0) {
        EnDinofos_ThawIfFrozen(self, play);
        if (self->actor.colChkInfo.health == 0) {
            if (self->actor.csId == CS_ID_NONE) {
                EnDinofos_SetupDie(self);
            } else {
                EnDinofos_SetupPlayCutscene(self);
            }
        } else if (EnDinofos_IsFacingPlayer(self) && (self->actor.xzDistToPlayer < 100.0f)) {
            EnDinofos_SetupStartBreatheFire(self);
        } else {
            EnDinofos_ChooseAction(self, play);
        }
    }
}

static void EnDinofos_EndCutscene(EnDinofos* self, PlayState* play) {
    if (self->subCamId != SUB_CAM_ID_DONE) {
        Camera* subCam = Play_GetCamera(play, self->subCamId);

        Play_SetCameraAtEye(play, CAM_ID_MAIN, &subCam->at, &subCam->eye);
        self->subCamId = SUB_CAM_ID_DONE;
        CutsceneManager_Stop(self->actor.csId);
        if (self->actor.colChkInfo.health == 0) {
            Player_SetCsAction(play, &self->actor, PLAYER_CSACTION_END);
        }
    }
}

void EnDinofos_Slash(EnDinofos* self, PlayState* play) {
    self->attackTimer++;
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x800);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (SkelAnime_Update(&self->skelAnime)) {
        FUN_0045189c((EffectBlure*)Effect_GetByIndex(self->effectIndex));
        self->knifeCollider.base.atFlags &= ~AT_ON;
        EnDinofos_ChooseAction(self, play);
    } else if (FUN_0022dc60(&self->skelAnime, 7.0f, 2.0f / 3)) {
        self->knifeCollider.base.atFlags |= AT_ON;
        EnDinofos_EnableBumperCollision(self);
    } else if (FUN_0022dc60(&self->skelAnime, 13.0f, 2.0f / 3)) {
        self->knifeCollider.base.atFlags &= ~AT_ON;
    } else if (FUN_0022dc60(&self->skelAnime, 11.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_ATTACK);
    } else if (FUN_004d19ec(&self->skelAnime) < 7.0f) {
        EnDinofos_Dodge(self, play);
    }
}

void EnDinofos_IntroCutsceneYell(EnDinofos* self, PlayState* play) {
    if (FUN_0022dc60(&self->skelAnime, 2.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_YELL);
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        EnDinofos_EndCutscene(self, play);
        self->actor.flags &= ~ACTOR_FLAG_FREEZE_EXCEPTION;
        self->actor.csId = CS_ID_NONE;
        EnDinofos_SetupIdle(self);
    }
}

static void EnDinofos_SetupIntroCutsceneYell(EnDinofos* self) {
    FUN_00515538(&self->skelAnime, EN_DINOFOS_ANIM_CRY, -3.0f);
    self->actionFunc = EnDinofos_IntroCutsceneYell;
}

void EnDinofos_IntroCutsceneLandAndBreatheFire(EnDinofos* self, PlayState* play) {
    Camera* subCam = Play_GetCamera(play, self->subCamId);

    self->cutsceneTimer++;
    if (self->cutsceneTimer <= 11) {
        Play_SetCameraAtEye(play, self->subCamId, &self->actor.focus.pos, &subCam->eye);
    }

    if (FUN_004d19ec(&self->skelAnime) > 35.0f) {
        if (FUN_0022dc60(&self->skelAnime, 38.0f, 2.0f / 3)) {
            if (play->unk_CDEC == 0) {
                switch (play->sceneNum) {
                    case SCENE_MITURIN:
                        play->lightSettingOverride = 11;
                        break;
                    case SCENE_HAKUGIN:
                        play->lightSettingOverride = 15;
                        break;
                    case SCENE_RANDOM:
                        play->lightSettingOverride = 9;
                        break;
                    case SCENE_LAST_LINK:
                        play->lightSettingOverride = 10;
                        break;
                }
            }
            play->unk_CDEC++;
        }

        Math_Vec3f_StepTo(&subCam->eye, &self->subCamEye, 10.0f);
        Play_SetCameraAtEye(play, self->subCamId, &self->actor.focus.pos, &subCam->eye);
        if (FUN_004d19ec(&self->skelAnime) <= 55.0f) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_DODO_J_FIRE);
        }
    }

    if (FUN_0022dc60(&self->skelAnime, 55.0f, 2.0f / 3) &&
        ((play->sceneNum == SCENE_MITURIN) || (play->sceneNum == SCENE_HAKUGIN) || (play->sceneNum == SCENE_RANDOM) ||
         (play->sceneNum == SCENE_LAST_LINK))) {
        play->unk_CDEC--;
        if (play->unk_CDEC <= 0) {
            play->lightSettingOverride = 0xFF;
            play->unk_CDEC = 0;
        }
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        EnDinofos_SetupIntroCutsceneYell(self);
    }
}

void EnDinofos_Die(EnDinofos* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        s32 envColorAlpha = self->envColorAlpha - 10;

        if (self->actor.category == ACTORCAT_ENEMY) {
            Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_PROP);
            EnDinofos_EndCutscene(self, play);
        }

        if (envColorAlpha <= 0) {
            Actor_Kill(&self->actor);
            self->envColorAlpha = 0;
        } else {
            self->envColorAlpha = envColorAlpha;
        }

        if (self->drawDmgEffAlpha > 0.0f) {
            self->drawDmgEffAlpha = self->envColorAlpha * (1.0f / 255.0f);
        }

        self->actor.shape.shadowAlpha = self->envColorAlpha;
    } else if (FUN_0022dc60(&self->skelAnime, 20.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_GERUDOFT_DOWN);
    }

    if (FUN_0022dc60(&self->skelAnime, 19.0f, 2.0f / 3) && (self->actor.depthInWater > 0.0f) &&
        (self->actor.depthInWater < 10.0f)) {
        Actor_PlaySfx(&self->actor, 0x100025E); // MM3D only; the sound is not identified
    }
}

#ifdef NON_MATCHING
// 1 word off: the game stores subCamAt.z (a core-register copy) through self + 0x800, ours through self.
static void EnDinofos_SetupIntroCutsceneBeforeFall(EnDinofos* self, PlayState* play) {
    Camera* subCam = Play_GetCamera(play, self->subCamId);
    Player* player = GET_PLAYER(play);
    Vec3f diffToPlayer;

    FUN_0046bf8c(&self->skelAnime, EN_DINOFOS_ANIM_JUMP, 1.0f, FUN_00240c08(&self->skelAnime, EN_DINOFOS_ANIM_JUMP),
                 FUN_00240c08(&self->skelAnime, EN_DINOFOS_ANIM_JUMP), ANIMMODE_ONCE, 0.0f);
    func_800BE33C(&subCam->eye, &subCam->at, &self->subCamRot, true);
    Math_Vec3f_Diff(&self->actor.world.pos, &player->actor.world.pos, &diffToPlayer);
    self->subCamEye.x = player->actor.world.pos.x + (0.4f * diffToPlayer.x);
    self->subCamEye.y = player->actor.world.pos.y + 5.0f;
    self->subCamEye.z = player->actor.world.pos.z + (0.4f * diffToPlayer.z);
    CopyF32(&self->subCamAt.x, &self->actor.world.pos.x);
    self->subCamAt.y = self->actor.focus.pos.y - 400.0f;
    CopyF32(&self->subCamAt.z, &self->actor.world.pos.z);
    self->subCamEyeStep = Math_Vec3f_DistXYZ(&subCam->eye, &self->subCamEye) * (1.0f / 30);
    self->subCamAtStep = Math_Vec3f_DistXYZ(&subCam->at, &self->subCamAt) * (1.0f / 30);
    self->cutsceneTimer = 30;
    self->actionFunc = EnDinofos_IntroCutsceneBeforeFall;
}

void EnDinofos_PlayCutscene(EnDinofos* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        if (self->actor.colChkInfo.health == 0) {
            CutsceneManager_Start(self->actor.csId, &self->actor);
            Player_SetCsAction(play, &self->actor, PLAYER_CSACTION_WAIT);
        } else {
            CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        }
        self->subCamId = CutsceneManager_GetCurrentSubCamId(self->actor.csId);
        if (self->actor.colChkInfo.health == 0) {
            Vec3f subCamEye;

            subCamEye.x = (Math_SinS(self->actor.shape.rot.y) * 150.0f) + self->actor.focus.pos.x;
            CopyF32(&subCamEye.y, &self->actor.focus.pos.y);
            subCamEye.z = (Math_CosS(self->actor.shape.rot.y) * 150.0f) + self->actor.focus.pos.z;
            Play_SetCameraAtEye(play, self->subCamId, &self->actor.focus.pos, &subCamEye);
            EnDinofos_SetupDie(self);
        } else {
            EnDinofos_SetupIntroCutsceneBeforeFall(self, play);
        }
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif

void EnDinofos_SetupCircleAroundPlayer(EnDinofos* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->actionFunc != EnDinofos_CircleAroundPlayer) {
        s16 rotY = player->actor.shape.rot.y - self->actor.shape.rot.y;

        if (ABS_ALT(rotY) > 0x7800) {
            if (Rand_ZeroOne() < 0.5f) {
                self->actor.speed = 6.0f;
            } else {
                self->actor.speed = -6.0f;
            }
        } else if (rotY >= 0) {
            self->actor.speed = 6.0f;
        } else {
            self->actor.speed = -6.0f;
        }

        if (self->actionFunc == EnDinofos_DodgeProjectile) {
            FUN_004f7144(&self->skelAnime, self->actor.speed * (1.0f / 6.0f));
        } else {
            FUN_0046bf8c(&self->skelAnime, EN_DINOFOS_ANIM_SIDESTEP, self->actor.speed * (1.0f / 6.0f), 0.0f, 0.0f,
                         ANIMMODE_LOOP, -4.0f);
        }

        self->actor.world.rot.y = BINANG_ADD(self->actor.shape.rot.y, 0x4000);
        self->circlingRate = 0.0f;
        self->sidestepTimer = ((s32)Rand_ZeroFloat(10.0f) + 5) * 3.0f / 2.0f + 0.5f;
    }

    self->actionFunc = EnDinofos_CircleAroundPlayer;
}

void EnDinofos_Walk(EnDinofos* self, PlayState* play) {
    f32 targetDist;

    SkelAnime_Update(&self->skelAnime);
    if (!EnDinofos_Dodge(self, play)) {
        if (Actor_OtherIsTargeted(play, &self->actor)) {
            targetDist = 170.0f;
        } else {
            targetDist = 70.0f;
        }

        Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x100);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        if (self->actor.xzDistToPlayer <= targetDist) {
            Math_StepToF(&self->actor.speed, -7.0f, 0.5f);
        } else {
            Math_StepToF(&self->actor.speed, 7.0f, 0.5f);
        }

        if (self->actor.xzDistToPlayer < 80.0f) {
            self->walkTimer = 0;
        }

        if (self->walkTimer != 0) {
            self->walkTimer--;
        } else {
            EnDinofos_ChooseAction(self, play);
        }

        if (FUN_0022dc60(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_0022dc60(&self->skelAnime, 6.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_WALK);
        }
    }
}

void EnDinofos_DodgeProjectile(EnDinofos* self, PlayState* play) {
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xBB8);
    Math_StepToF(&self->actor.speed, 0.0f, 2.0f);
    FUN_004f7144(&self->skelAnime,
                 (1.0f + fabsf(self->actor.speed * (1.0f / 15.0f))) * ((self->actor.speed >= 0.0f) ? 1.0f : -1.0f));
    self->actor.world.rot.y = BINANG_ADD(self->actor.shape.rot.y, 0x4000);
    SkelAnime_Update(&self->skelAnime);
    if (self->sidestepTimer != 0) {
        self->sidestepTimer--;
    } else {
        EnDinofos_ChooseAction(self, play);
    }
    if (FUN_0022dc60(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_0022dc60(&self->skelAnime, 5.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_WALK);
    }
}

// Inlined into EnDinofos_ChooseJump.
static void EnDinofos_SetupJump(EnDinofos* self) {
    if (self->jumpType == DINOFOS_JUMP_TYPE_BACKWARD) {
        self->actor.speed = -10.0f;
        self->actor.velocity.y = 9.0f;
        self->bodyAndFireCollider.base.acFlags |= AC_ON;
    } else {
        self->actor.velocity.y = 12.5f;
        if (self->jumpType == DINOFOS_JUMP_TYPE_FORWARD) {
            self->actor.speed = 4.5f;
        }
    }

    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_JUMP);
    self->actionFunc = EnDinofos_Jump;
}

// Inlined into EnDinofos_ChooseJump.
static void EnDinofos_SetupJumpSlash(EnDinofos* self) {
    self->actor.speed = 8.0f;
    self->actor.velocity.y = 16.0f;
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_JUMP);
    self->attackTimer = 0;
    self->timer2 = -1;
    self->actionFunc = EnDinofos_JumpSlash;
}

void EnDinofos_ChooseJump(EnDinofos* self, PlayState* play) {
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x1000);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    SkelAnime_Update(&self->skelAnime);
    if (FUN_0022dc60(&self->skelAnime, 1.0f, 2.0f / 3)) {
        if (self->jumpType == DINOFOS_JUMP_TYPE_SLASH) {
            EnDinofos_SetupJumpSlash(self);
        } else {
            EnDinofos_SetupJump(self);
        }
    }
}

static void EnDinofos_SetupIntroCutsceneLandAndBreatheFire(EnDinofos* self, PlayState* play) {
    if (self->cutsceneTimer < 15) {
        FUN_0043f6b4(play, NA_BGM_MINI_BOSS);
    }
    FUN_0050f550(&self->skelAnime, EN_DINOFOS_ANIM_INTRO);
    self->subCamEye.x = (Math_SinS(self->actor.shape.rot.y + 0x200) * 123.0f) + self->actor.world.pos.x;
    self->subCamEye.y = self->actor.floorHeight + 11.0f;
    self->subCamEye.z = (Math_CosS(self->actor.shape.rot.y + 0x200) * 123.0f) + self->actor.world.pos.z;
    Actor_PlaySfx(&self->actor, NA_SE_EN_BOMCHU_WALK);
    self->cutsceneTimer = 0;
    self->timer2 = -1;
    self->actionFunc = EnDinofos_IntroCutsceneLandAndBreatheFire;
}

void EnDinofos_IntroCutsceneFall(EnDinofos* self, PlayState* play) {
    Camera* subCam = Play_GetCamera(play, self->subCamId);
    Vec3f subCamAt;
    f32 atY;

    Math_Vec3f_StepTo(&subCam->eye, &self->subCamEye, 10.0f);
    self->cutsceneTimer++;

    if (self->cutsceneTimer == 15) {
        FUN_0043f6b4(play, NA_BGM_MINI_BOSS);
    }

    CopyF32(&subCamAt.x, &subCam->at.x);
    atY = subCam->at.y;
    subCamAt.y = atY;
    CopyF32(&subCamAt.z, &subCam->at.z);
    Math_Vec3f_StepTo(&subCamAt, &self->actor.world.pos, 20.0f);
    subCamAt.y = atY;
    if (self->actor.focus.pos.y <= subCam->at.y) {
        subCamAt.y = self->actor.focus.pos.y;
    } else {
        subCamAt.y = subCam->at.y;
    }

    Play_SetCameraAtEye(play, self->subCamId, &subCamAt, &subCam->eye);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnDinofos_SetupIntroCutsceneLandAndBreatheFire(self, play);
    }
}
}
