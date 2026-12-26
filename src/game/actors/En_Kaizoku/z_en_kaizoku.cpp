/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. EnKaizoku_Stunned's 90 is mm's 60 scaled for 30 frames a second, and it
 * sets the hookshot flag before it clears the damage effect. EnKaizoku_ReactToPlayer's slash case has no `return true`
 * of its own (the function returns true after it), and mm's FAKE label is gone. EnKaizoku_PlayerLoss splits mm's case 1
 * in two: one state plays animation 15 and the shout, the next plays the sword swing and starts the textbox.
 * EnKaizoku_SetupSpinDodge has no `this->skelAnime.playSpeed = 1.0f;`, its combatTimer is 9 (mm's 6, scaled for 30
 * frames a second), and it sets circlingRate before action.
 * EnKaizoku_SetupPlayerLoss sets combatTimer to 45 (mm's 30, scaled for 30 frames a second) and clears actor.speed
 * right after it (mm clears it last); CutsceneManager_IsNext and CutsceneManager_Queue take MM3D's second argument.
 * EnKaizoku_Slash takes `PlayState* play` directly (no play2 alias), asks FUN_004cfac0 about frames 2 and 9 (mm's
 * Animation_OnFrame at 1 and 6), calls the MM3D-only FUN_004c3660 on the sword's blure effect before the attack
 * sound, and sets lookTimer to 30 (mm's 20, scaled for 30 frames a second).
 */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

void EnKaizoku_Stunned(EnKaizoku* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) {
        if ((self->drawDmgEffTimer != 0) && (self->drawDmgEffTimer < 90)) {
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
        }
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        self->actor.speed = 0.0f;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (self->actor.speed < 0.0f) {
            self->actor.speed += 0.05f;
        }
    }

    if ((self->iceTimer == 0) && (self->drawDmgEffTimer == 0) &&
        !CHECK_FLAG_ALL(self->actor.flags, ACTOR_FLAG_HOOKSHOT_ATTACHED) &&
        (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->animationsDisabled = false;
        EnKaizoku_ReactToPlayer(self, play, true);

        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
            (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, KAIZOKU_BODYPART_MAX, 2, 0.7f, 0.4f);
            self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
            self->drawDmgEffTimer = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        }
    }
}

#ifdef NON_MATCHING
// 67 words off, most of them literal-pool offsets one word out: the game addresses curFrame and playSpeed from the
// skeleton plus 0x3C, which this does not, and allocates the yaw differences' registers the other way.
void EnKaizoku_SpinAttack(EnKaizoku* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 curFrame = FUN_004ab850(&self->skelAnime);
    s16 yawDiff;
    s16 angleToPlayer;
    s32 pad;

    if (self->spinAttackState < 2) {
        if (self->swordCollider.base.atFlags & AT_BOUNCED) {
            self->swordCollider.base.atFlags &= ~(AT_BOUNCED | AT_HIT);
            self->spinAttackState = 1;
            self->skelAnime.unk_3C.playSpeed = 1.0f;
        }
    }

    if (self->skelAnime.unk_3C.curFrame <= 8.0f) {
        self->actor.shape.rot.y = self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    } else if (FUN_004cfac0(&self->skelAnime, 18.6f, 2.0f / 3)) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->leftFootPos, 3.0f, 2, 2.0f, 0, 0, false);
        Actor_SpawnFloorDustRing(play, &self->actor, &self->rightFootPos, 3.0f, 2, 2.0f, 0, 0, false);
        self->actor.speed = 10.0f;
        self->swordState = 1;
        Actor_PlaySfx(&self->actor, NA_SE_EN_PIRATE_ATTACK);
    } else if (FUN_004cfac0(&self->skelAnime, 27.0f, 2.0f / 3)) {
        self->actor.speed = 0.0f;
    } else if (FUN_004cfac0(&self->skelAnime, 30.0f, 2.0f / 3)) {
        self->swordState = -1;
    }

    self->animationsDisabled = false;
    if ((curFrame >= self->animEndFrame) && (self->spinAttackState < 2)) {
        if (!Actor_IsFacingPlayer(&self->actor, 0x1554)) {
            EnKaizoku_SetupReady(self);
            self->combatTimer = (Rand_ZeroOne() * 5.0f + 5.0f) * 3.0f * 0.5f + 0.5f;
            self->lookTimer = 69;
            return;
        }

        if (self->spinAttackState != 0) {
            EnKaizoku_SetupRollBack(self);
            return;
        }

        if ((Rand_ZeroOne() > 0.7f) || (self->actor.xzDistToPlayer >= 120.0f)) {
            EnKaizoku_SetupReady(self);
            self->combatTimer = (Rand_ZeroOne() * 5.0f + 5.0f) * 3.0f * 0.5f + 0.5f;
            return;
        }

        self->actor.world.rot.y = self->actor.yawTowardsPlayer;
        if (BREG(12) * 0.1f + 0.01f * 40.0f < Rand_ZeroOne()) {
            EnKaizoku_SetupBlock(self);
            return;
        }

        angleToPlayer = ABS_ALT(player->actor.shape.rot.y - self->actor.shape.rot.y);
        if (angleToPlayer <= 0x2710) {
            yawDiff = ABS_ALT(self->actor.yawTowardsPlayer - self->actor.shape.rot.y);
            if (yawDiff > 0x4000) {
                self->actor.world.rot.y = self->actor.yawTowardsPlayer;
                EnKaizoku_SetupCircle(self);
            } else {
                EnKaizoku_ReactToPlayer(self, play, true);
            }
        } else {
            EnKaizoku_SetupCircle(self);
        }
    }
}
#endif
s32 EnKaizoku_ReactToPlayer(EnKaizoku* self, PlayState* play, s16 arg2) {
    Player* player = GET_PLAYER(play);
    s16 angleToWall = ABS_ALT(self->actor.wallYaw - self->actor.shape.rot.y);
    s16 angleToPlayer = ABS_ALT(self->actor.yawTowardsPlayer - self->actor.shape.rot.y);
    Actor* explosiveActor;

    if (func_800BE184(play, &self->actor, 100.0f, 0x2710, 0x4000, self->actor.shape.rot.y)) {
        if (player->meleeWeaponAnimation == PLAYER_MWA_JUMPSLASH_START) {
            if (self->action != KAIZOKU_ACTION_SPIN_DODGE) {
                EnKaizoku_SetupSpinDodge(self, play);
            }
            return true;
        } else {
            EnKaizoku_SetupBlock(self);
            return true;
        }
    } else if (func_800BE184(play, &self->actor, 100.0f, 0x5DC0, 0x2AA8, self->actor.shape.rot.y)) {
        self->actor.shape.rot.y = self->actor.world.rot.y = self->actor.yawTowardsPlayer;
        if ((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) && (ABS_ALT(angleToWall) < 0x2EE0) &&
            (self->actor.xzDistToPlayer < 90.0f)) {
            if (self->action != KAIZOKU_ACTION_JUMP) {
                EnKaizoku_SetupJump(self);
            }
            return true;
        } else if (player->meleeWeaponAnimation == PLAYER_MWA_JUMPSLASH_START) {
            if (self->action != KAIZOKU_ACTION_SPIN_DODGE) {
                EnKaizoku_SetupSpinDodge(self, play);
            }
        } else if (self->actor.xzDistToPlayer < BREG(11) + 180.0f) {
            EnKaizoku_SetupBlock(self);
        } else if (self->action != KAIZOKU_ACTION_ROLL_BACK) {
            EnKaizoku_SetupRollBack(self);
        }
        return true;
    }

    explosiveActor = Actor_FindNearby(play, &self->actor, -1, ACTORCAT_EXPLOSIVES, 80.0f);
    if (explosiveActor != NULL) {
        self->actor.shape.rot.y = self->actor.world.rot.y = self->actor.yawTowardsPlayer;

        if (((self->actor.bgCheckFlags & BGCHECKFLAG_WALL) && (angleToWall < 0x2EE0)) ||
            (explosiveActor->id == ACTOR_EN_BOM_CHU)) {
            if ((explosiveActor->id == ACTOR_EN_BOM_CHU) &&
                (Actor_WorldDistXYZToActor(&self->actor, explosiveActor) < 80.0f) &&
                (BINANG_ADD(self->actor.shape.rot.y - explosiveActor->world.rot.y, 0x8000) < 0x4000)) {
                if (self->action != KAIZOKU_ACTION_JUMP) {
                    EnKaizoku_SetupJump(self);
                }
            } else {
                EnKaizoku_SetupBlock(self);
            }

            return true;
        }

        if (self->action != KAIZOKU_ACTION_ROLL_BACK) {
            EnKaizoku_SetupRollBack(self);
        }
        return true;
    }

    if (arg2) {
        s16 yawDiff;

        if (angleToPlayer >= 0x2710) {
            EnKaizoku_SetupBlock(self);
        } else {
            yawDiff = player->actor.shape.rot.y - self->actor.shape.rot.y;
            if ((self->actor.xzDistToPlayer <= 65.0f) && !Actor_OtherIsTargeted(play, &self->actor) &&
                (ABS_ALT(yawDiff) < 0x5000)) {
                if (self->action != KAIZOKU_ACTION_SLASH) {
                    EnKaizoku_SetupSlash(self);
                }
            } else if (self->action != KAIZOKU_ACTION_CIRCLE) {
                EnKaizoku_SetupCircle(self);
            }
        }
        return true;
    }

    return false;
}

void EnKaizoku_PlayerLoss(EnKaizoku* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 1, 0xFA0, 1);
    self->subCamEye.x = Math_SinS(self->actor.yawTowardsPlayer) * 155.0f + self->actor.world.pos.x;
    self->subCamEye.y = self->actor.world.pos.y + 10.0f;
    self->subCamEye.z = Math_CosS(self->actor.yawTowardsPlayer) * 115.0f + self->actor.world.pos.z;

    self->subCamAt.x = Math_SinS(self->actor.yawTowardsPlayer) + self->actor.world.pos.x;
    self->subCamAt.y = self->actor.world.pos.y + 30.0f;
    self->subCamAt.z = Math_CosS(self->actor.yawTowardsPlayer) * 11.0f + self->actor.world.pos.z;

    switch (self->cutsceneState) {
        case 0:
            if (curFrame >= self->animEndFrame) {
                EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_LOWER_WEAPONS);
                self->textIdOffset = KAIZOKU_TALK_PLAYER_DEFEAT;
                self->cutsceneTimer = 0;
                self->cutsceneState++;
            }
            break;

        case 1:
            if (curFrame >= self->animEndFrame) {
                EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_15);
                Actor_PlaySfx(&self->actor, NA_SE_EN_LAST2_SHOUT);
                self->cutsceneTimer = 0;
                self->cutsceneState++;
            }
            break;

        case 2:
            if (curFrame >= self->animEndFrame) {
                s32 textId;

                EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_DEMONSTRATIVE_SWORD_SWING);
                textId = self->textType * 4 + self->textIdOffset;
                Message_StartTextbox(play, sKaizokuTextIds[textId], &self->actor);
                self->cutsceneTimer = 0;
                self->cutsceneState++;
            }
            break;

        case 3:
            if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
                Message_CloseTextbox(play);
                Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_END);
                CutsceneManager_Stop(self->csId);
                self->subCamId = SUB_CAM_ID_DONE;
                play->nextEntrance = play->setupExitList[self->exitIndex];
                gCommonData.nextCutsceneIndex = 0;
                Scene_SetExitFade(play);
                play->transitionTrigger = TRANS_TRIGGER_START;
                self->cutsceneState++;
                self->action = KAIZOKU_ACTION_SCENE_FADE;
            }
            break;

        default:
            break;
    }

    if (self->subCamId != SUB_CAM_ID_DONE) {
        self->subCamUp.x = 0.0f;
        self->subCamUp.y = 1.0f;
        self->subCamUp.z = 0.0f;
        Play_SetCameraAtEyeUp(play, self->subCamId, &self->subCamAt, &self->subCamEye, &self->subCamUp);
    }
}

#ifdef NON_MATCHING
// 7 words off.
static void EnKaizoku_SetupSpinAttack(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_SPIN_ATTACK);
    self->swordCollider.base.atFlags &= ~(AT_BOUNCED | AT_HIT);
    self->spinAttackState = 0;
    self->action = KAIZOKU_ACTION_SPIN_ATTACK;
    self->actionFunc = EnKaizoku_SpinAttack;
    self->actor.speed = 0.0f;
}

void EnKaizoku_RollBack(EnKaizoku* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    self->animationsDisabled = false;
    if (curFrame >= self->animEndFrame) {
        if ((self->actor.xzDistToPlayer < 170.0f) && (self->actor.xzDistToPlayer > 140.0f) && (Rand_ZeroOne() < 0.2f)) {
            EnKaizoku_SetupSpinAttack(self);
        } else {
            EnKaizoku_SetupBlock(self);
        }
    }
    if (!(play->frames & 0x5F)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_PIRATE_BREATH);
    }
}
#endif

void EnKaizoku_SetupSpinDodge(EnKaizoku* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_SIDESTEP);
    if (Math_SinS(player->actor.shape.rot.y - self->actor.shape.rot.y) > 0.0f) {
        self->actor.speed = -10.0f;
    } else if (Math_SinS(player->actor.shape.rot.y - self->actor.shape.rot.y) < 0.0f) {
        self->actor.speed = 10.0f;
    } else if (Rand_ZeroOne() > 0.5f) {
        self->actor.speed = 10.0f;
    } else {
        self->actor.speed = -10.0f;
    }

    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->combatTimer = 9;
    self->circlingRate = 0.0f;
    self->action = KAIZOKU_ACTION_SPIN_DODGE;
    self->actionFunc = EnKaizoku_SpinDodge;
}

void EnKaizoku_SetupPlayerLoss(EnKaizoku* self, PlayState* play) {
    if (self->subCamId == SUB_CAM_ID_DONE) {
        if (!CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_Queue(self->csId, 1);
            return;
        }
        CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
    }

    Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_96);
    self->subCamId = CutsceneManager_GetCurrentSubCamId(self->actor.csId);
    self->combatTimer = 45;
    self->actor.speed = 0.0f;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->cutsceneTimer = 0;
    self->cutsceneState = 0;
    self->animationsDisabled = false;
    self->action = KAIZOKU_ACTION_HIDDEN;
    self->actionFunc = EnKaizoku_PlayerLoss;
}

void EnKaizoku_Slash(EnKaizoku* self, PlayState* play) {
    f32 curFrame;
    s16 rotYDelta;
    s16 rotYDelta2;
    Player* player = GET_PLAYER(play);

    curFrame = FUN_004ab850(&self->skelAnime);
    rotYDelta = ABS_ALT(player->actor.shape.rot.y - self->actor.shape.rot.y);
    rotYDelta2 = ABS_ALT(self->actor.yawTowardsPlayer - self->actor.shape.rot.y);
    self->actor.speed = 0.0f;

    if (FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3)) {
        FUN_004c3660(Effect_GetByIndex(self->blureIndex));
        Actor_PlaySfx(&self->actor, 0x1000600);
        self->swordState = 1;
    } else if (FUN_004cfac0(&self->skelAnime, 9.0f, 2.0f / 3)) {
        self->swordState = -1;
    }

    if (self->swordCollider.base.atFlags & AT_BOUNCED) {
        self->swordState = -1;
        self->swordCollider.base.atFlags &= ~(AT_BOUNCED | AT_HIT);
        EnKaizoku_SetupRollBack(self);
        return;
    }

    self->animationsDisabled = false;
    if (curFrame >= self->animEndFrame) {
        if (!Actor_IsFacingPlayer(&self->actor, 0x1554)) {
            EnKaizoku_SetupReady(self);

            if (rotYDelta2 > 0x4000) {
                self->lookTimer = 30;
            }
        } else {
            if ((Rand_ZeroOne() > 0.7f) || (self->actor.xzDistToPlayer >= 120.0f)) {
                EnKaizoku_SetupReady(self);
                return;
            }

            self->actor.world.rot.y = self->actor.yawTowardsPlayer;

            if (BREG(12) * 0.1f + 0.01f * 40.0f < Rand_ZeroOne()) {
                EnKaizoku_SetupBlock(self);
            } else if (rotYDelta <= 0x2710) {
                if (rotYDelta2 > 0x4000) {
                    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
                    EnKaizoku_SetupCircle(self);
                } else {
                    EnKaizoku_ReactToPlayer(self, play, true);
                }
            } else {
                EnKaizoku_SetupCircle(self);
            }
        }
    }
}
}
