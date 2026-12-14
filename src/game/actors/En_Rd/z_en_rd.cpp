/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rd/z_en_rd.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame counts: the
 * Sun's Song stuns for 900 frames (mm's 600), and the color filters last 383 and 60 frames (mm's 255 and 40).
 * MM3D clears the skeleton's unk_89 (the actor's 0x281) before each change of animation. EnRd_Dead compares alpha with
 * 120 (mm's 180) and lowers it by 3 a frame (mm's 5), shrinks scale.y by (75.0f / 1000000.0f) * 2.0f / 3.0f a frame
 * (mm's 75.0f / 1000000.0f), and plays its sound on frame 29 only (mm's 33 or 40). EnRd_Pirouette ends after the cry:
 * mm's turn by pirouetteAngularVelocity at its end is not in it. The inlined EnRd_SetupAttemptPlayerFreeze sets only
 * the action and actionFunc (mm's also changes the animation). The dance setups scale the judder timer to 30 frames a
 * second (`* 3.0f / 2.0f + 0.5f`); both set EN_RD_ACTION_CLAPPING_DANCE and FUN_003656d0, and differ only in the
 * animation (19, 20). FUN_004e04f4 is mm's func_800B715C. EnRd_AttemptPlayerFreeze freezes the player for 90
 * frames (mm's 60), has no Rumble_Request, and computes the yaw as yawTowardsPlayer less the sum of the three turns;
 * FUN_002d4b90 is mm's Player_SetAutoLockOnActor. EnRd_SetupWalkToPlayer (inlined there) changes animation 15;
 * it is static here, so its out-of-line copy at 0x4A4550 (a near miss) is not built. MM3D clears unk_281 through
 * the skeleton (EnRdSkeleton, whose byte 0x89 it is), with EnRdSkeleton_ClearUnk89.
 * EnRd_Crouch's skeleton update is FUN_004cfab0.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Rd/z_en_rd.h"

extern "C" {

static void EnRdSkeleton_ClearUnk89(EnRdSkeleton* skeleton) {
    skeleton->unk_89 = 0;
}

void EnRd_SetupStunned(EnRd* self) {
    self->action = EN_RD_ACTION_STUNNED;
    self->stunTimer = 10;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (gCommonData.sunsSongState != SUNSSONG_INACTIVE) {
        self->stunnedBySunsSong = true;
        self->sunsSongStunTimer = 900;
        Actor_PlaySfx(&self->actor, NA_SE_EN_LIGHT_ARROW_HIT);
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_GRAY, COLORFILTER_INTENSITY_FLAG | 200,
                             COLORFILTER_BUFFLAG_OPA, 383);
    } else if (self->damageEffect == EN_RD_DMGEFF_STUN) {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_BLUE, 200, COLORFILTER_BUFFLAG_OPA, 60);
    } else if (self->damageEffect == EN_RD_DMGEFF_ZORA_MAGIC) {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_BLUE, 200, COLORFILTER_BUFFLAG_OPA, 60);
    }
    self->actionFunc = EnRd_Stunned;
}

static void EnRd_UpdateParentForOtherRedeads(PlayState* play, Actor* thisx, s32 setParent) {
    Actor* enemyIterator = play->actorCtx.actorLists[ACTORCAT_ENEMY].head;

    while (enemyIterator != NULL) {
        if ((enemyIterator->id != ACTOR_EN_RD) || (enemyIterator == thisx) ||
            (EN_RD_GET_TYPE(enemyIterator) < EN_RD_TYPE_DOES_NOT_MOURN_IF_WALKING)) {
            enemyIterator = enemyIterator->next;
            continue;
        }

        if (setParent) {
            enemyIterator->parent = thisx;
        } else if (thisx == enemyIterator->parent) {
            enemyIterator->parent = NULL;
        }

        enemyIterator = enemyIterator->next;
    }
}

static s32 EnRd_ShouldNotDance(PlayState* play) {
    if ((Player_GetMask(play) == PLAYER_MASK_GIBDO) || (Player_GetMask(play) == PLAYER_MASK_CAPTAIN) ||
        (Player_GetMask(play) == PLAYER_MASK_GARO)) {
        return false;
    }

    return true;
}

#ifdef NON_MATCHING
// 11 words off: the 0 stored into skeleton.unk_89 and action is kept in r5, where the game sets a register to 0 for
// each.
void EnRd_SetupIdle(EnRd* self) {
    self->skeleton.unk_89 = 0;
    if (EN_RD_GET_TYPE(&self->actor) != EN_RD_TYPE_CRYING) {
        Animation_MorphToLoop(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_IDLE, -6.0f);
    } else {
        FUN_00512ba4(&self->skeleton.skelAnime, EN_RD_ANIM_SOBBING);
    }

    self->action = EN_RD_ACTION_IDLE;
    self->animationJudderTimer = (Rand_ZeroOne() * 10.0f) + 5.0f;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnRd_Idle;
}
#endif

static void EnRd_SetupAttemptPlayerFreeze(EnRd* self) {
    self->action = EN_RD_ACTION_ATTEMPTING_PLAYER_STUN;
    self->actionFunc = EnRd_AttemptPlayerFreeze;
}

static void EnRd_SetupWalkToPlayer(EnRd* self, PlayState* play) {
    f32 endFrame = FUN_00240c08(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_WALK);

    EnRdSkeleton_ClearUnk89(&self->skeleton);
    FUN_0046bf8c(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_WALK, 1.0f, 4.0f, endFrame,
                 ANIMMODE_LOOP_INTERP, -4.0f);
    self->actor.speed = 0.4f;
    self->action = EN_RD_ACTION_WALKING_TO_PLAYER_OR_RELEASING_GRAB;
    self->actionFunc = EnRd_WalkToPlayer;
}

void EnRd_AttemptPlayerFreeze(EnRd* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yaw = self->actor.yawTowardsPlayer - (self->actor.shape.rot.y + self->headRotY + self->torsoRotY);

    if (ABS_ALT(yaw) < 0x2008) {
        if (!(self->flags & EN_RD_FLAG_CANNOT_FREEZE_PLAYER)) {
            player->actor.freezeTimer = 90;
            FUN_002d4b90(play, &self->actor);
        }
        Actor_PlaySfx(&self->actor, NA_SE_EN_REDEAD_AIM);
        EnRd_SetupWalkToPlayer(self, play);
    }
}

#ifdef NON_MATCHING
// 17 words off: the 0 stored into skeleton.unk_89 and danceEndTimer is kept in r5, where the game sets a register to 0
// for each.
void FUN_00482660(EnRd* self) {
    self->skeleton.unk_89 = 0;
    Animation_MorphToLoop(&self->skeleton.skelAnime, (struct AnimationHeader*)19, -6.0f);
    self->action = EN_RD_ACTION_CLAPPING_DANCE;
    self->animationJudderTimer = ((Rand_ZeroOne() * 10.0f) + 5.0f) * 3.0f / 2.0f + 0.5f;
    self->danceEndTimer = 0;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = FUN_003656d0;
}
#endif

#ifdef NON_MATCHING
// 17 words off: the 0 stored into skeleton.unk_89 and danceEndTimer is kept in r5, where the game sets a register to 0
// for each.
void FUN_004bb83c(EnRd* self) {
    self->skeleton.unk_89 = 0;
    Animation_MorphToLoop(&self->skeleton.skelAnime, (struct AnimationHeader*)20, -6.0f);
    self->action = EN_RD_ACTION_CLAPPING_DANCE;
    self->animationJudderTimer = ((Rand_ZeroOne() * 10.0f) + 5.0f) * 3.0f / 2.0f + 0.5f;
    self->danceEndTimer = 0;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = FUN_003656d0;
}
#endif

#ifdef NON_MATCHING
// 35 words off: the 0 stored into skeleton.unk_89 is kept in a register from the start, where the game sets r1 to 0 for
// it, and the two hint ids then take r8 and r9.
void FUN_003656d0(EnRd* self, PlayState* play) {
    FUN_004cfab0(&self->skeleton.skelAnime);
    Math_SmoothStepToS(&self->headRotY, 0, 1, 0x64, 0);
    Math_SmoothStepToS(&self->torsoRotY, 0, 1, 0x64, 0);

    if (self->isMourning) {
        EnRd_SetupAttemptPlayerFreeze(self);
    }

    self->isMourning = false;
    if ((self->actor.xzDistToPlayer <= 150.0f) && EnRd_ShouldNotDance(play) && FUN_004e04f4(play)) {
        if (EN_RD_GET_TYPE(&self->actor) == EN_RD_TYPE_GIBDO) {
            self->actor.hintId = TATL_HINT_ID_GIBDO;
        } else {
            self->actor.hintId = TATL_HINT_ID_REDEAD;
        }
        self->skeleton.unk_89 = 0;
        FUN_0046bf8c(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_LOOK_BACK, 0.0f, 0.0f, 19.0f,
                     ANIMMODE_ONCE, -10.0f);
        self->actionFunc = EnRd_EndClappingOrSquattingDanceWhenPlayerIsClose;
    }

    if (EnRd_ShouldNotDance(play)) {
        if (EN_RD_GET_TYPE(&self->actor) == EN_RD_TYPE_GIBDO) {
            self->actor.hintId = TATL_HINT_ID_GIBDO;
        } else {
            self->actor.hintId = TATL_HINT_ID_REDEAD;
        }
        EnRd_SetupIdle(self);
    }

    if ((play->gameplayFrames & 0x5F) == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_REDEAD_CRY);
    }
}
#endif

#ifdef NON_MATCHING
// 35 words off: the 0 stored into skeleton.unk_89 is kept in a register from the start, where the game sets r1 to 0 for
// it, and the two hint ids then take r8 and r9.
void FUN_003d49ac(EnRd* self, PlayState* play) {
    FUN_004cfab0(&self->skeleton.skelAnime);
    Math_SmoothStepToS(&self->headRotY, 0, 1, 0x64, 0);
    Math_SmoothStepToS(&self->torsoRotY, 0, 1, 0x64, 0);

    if (self->isMourning) {
        EnRd_SetupAttemptPlayerFreeze(self);
    }

    self->isMourning = false;
    if ((self->actor.xzDistToPlayer <= 150.0f) && EnRd_ShouldNotDance(play) && FUN_004e04f4(play)) {
        if (EN_RD_GET_TYPE(&self->actor) == EN_RD_TYPE_GIBDO) {
            self->actor.hintId = TATL_HINT_ID_GIBDO;
        } else {
            self->actor.hintId = TATL_HINT_ID_REDEAD;
        }
        self->skeleton.unk_89 = 0;
        FUN_0046bf8c(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_LOOK_BACK, 0.0f, 0.0f, 19.0f,
                     ANIMMODE_ONCE, -10.0f);
        self->actionFunc = EnRd_EndClappingOrSquattingDanceWhenPlayerIsClose;
    }

    if (EnRd_ShouldNotDance(play)) {
        if (EN_RD_GET_TYPE(&self->actor) == EN_RD_TYPE_GIBDO) {
            self->actor.hintId = TATL_HINT_ID_GIBDO;
        } else {
            self->actor.hintId = TATL_HINT_ID_REDEAD;
        }
        EnRd_SetupIdle(self);
    }

    if ((play->gameplayFrames & 0x5F) == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_REDEAD_CRY);
    }
}
#endif

void EnRd_Pirouette(EnRd* self, PlayState* play) {
    FUN_004cfab0(&self->skeleton.skelAnime);
    Math_SmoothStepToS(&self->headRotY, 0, 1, 0x64, 0);
    Math_SmoothStepToS(&self->torsoRotY, 0, 1, 0x64, 0);

    if (self->isMourning) {
        EnRd_SetupAttemptPlayerFreeze(self);
    }

    self->isMourning = false;
    if ((self->actor.xzDistToPlayer <= 150.0f) && EnRd_ShouldNotDance(play) && FUN_004e04f4(play)) {
        if (EN_RD_GET_TYPE(&self->actor) == EN_RD_TYPE_GIBDO) {
            self->actor.hintId = TATL_HINT_ID_GIBDO;
        } else {
            self->actor.hintId = TATL_HINT_ID_REDEAD;
        }
        self->actionFunc = EnRd_EndPirouetteWhenPlayerIsClose;
    }

    if (EnRd_ShouldNotDance(play)) {
        if (EN_RD_GET_TYPE(&self->actor) == EN_RD_TYPE_GIBDO) {
            self->actor.hintId = TATL_HINT_ID_GIBDO;
        } else {
            self->actor.hintId = TATL_HINT_ID_REDEAD;
        }
        EnRd_SetupIdle(self);
    }

    if ((play->gameplayFrames & 0x5F) == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_REDEAD_CRY);
    }
}

void EnRd_RiseFromCoffin(EnRd* self, PlayState* play) {
    if (self->actor.shape.rot.x != -0x4000) {
        Math_SmoothStepToS(&self->actor.shape.rot.x, 0, 1, 0x7D0, 0);
        if (Math_SmoothStepToF(&self->actor.world.pos.y, self->actor.home.pos.y, 0.3f, 2.0f, 0.3f) == 0.0f) {
            self->actor.gravity = -3.5f;
            EnRd_SetupIdle(self);
        }
    } else {
        if (self->actor.world.pos.y == self->actor.home.pos.y) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_REDEAD_CRY);
        }

        if (Math_SmoothStepToF(&self->actor.world.pos.y, self->actor.home.pos.y + 50.0f, 0.3f, 2.0f, 0.3f) == 0.0f) {
            if (self->coffinRiseForwardAccelTimer != 0) {
                self->coffinRiseForwardAccelTimer--;
                Math_SmoothStepToF(&self->actor.speed, 6.0f, 0.3f, 1.0f, 0.3f);
            } else if (Math_SmoothStepToF(&self->actor.speed, 0.0f, 0.3f, 1.0f, 0.3f) == 0.0f) {
                Math_SmoothStepToS(&self->actor.shape.rot.x, 0, 1, 0x7D0, 0);
            }
        }
    }
}

void FUN_002e6f40(EnRd* self, PlayState* play) {
    if (FUN_004cfab0(&self->skeleton.skelAnime)) {
        EnRd_SetupIdle(self);
    }
}

#ifdef NON_MATCHING
// 28 words off: after each CopyF32 into parentPos the parent is loaded again, where the game keeps it in r0, and the
// 0 stored into skeleton.unk_89 in the inlined EnRd_SetupCrouch is kept in r5, where the game sets r1 to 0 for it.
static void EnRd_SetupCrouch(EnRd* self) {
    self->skeleton.unk_89 = 0;
    FUN_0046bf8c(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_STAND_UP, -1.0f,
                 FUN_00240c08(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_STAND_UP), 0.0f,
                 ANIMMODE_ONCE, -4.0f);
    self->action = EN_RD_ACTION_CROUCHING;
    self->actionFunc = FUN_002e6f40;
}

void EnRd_WalkToParent(EnRd* self, PlayState* play) {
    s32 pad;
    s16 yaw;
    Vec3f parentPos;

    if (self->actor.parent != NULL) {
        CopyF32(&parentPos.x, &self->actor.parent->world.pos.x);
        CopyF32(&parentPos.y, &self->actor.parent->world.pos.y);
        CopyF32(&parentPos.z, &self->actor.parent->world.pos.z);
        yaw = FUN_004e81c4(&self->actor, &parentPos);

        Math_SmoothStepToS(&self->actor.shape.rot.y, yaw, 1, 0xFA, 0);
        if (FUN_004f8534(&self->actor, &parentPos) >= 45.0f) {
            self->actor.speed = 0.4f;
        } else {
            self->actor.speed = 0.0f;
            if (EN_RD_GET_TYPE(&self->actor) != EN_RD_TYPE_CRYING) {
                EnRd_SetupIdle(self);
            } else {
                EnRd_SetupCrouch(self);
            }
        }
        Math_SmoothStepToS(&self->headRotY, 0, 1, 0x64, 0);
        Math_SmoothStepToS(&self->torsoRotY, 0, 1, 0x64, 0);
    } else {
        EnRd_SetupWalkToPlayer(self, play);
    }

    self->actor.world.rot.y = self->actor.shape.rot.y;
    FUN_004cfab0(&self->skeleton.skelAnime);

    if (FUN_004cfac0(&self->skeleton.skelAnime, 10.0f, 2.0f / 3) ||
        FUN_004cfac0(&self->skeleton.skelAnime, 22.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_WALK);
    } else if ((play->gameplayFrames & 0x5F) == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_REDEAD_CRY);
    }
}
#endif

void EnRd_Dead(EnRd* self, PlayState* play) {
    if (self->actor.category != ACTORCAT_PROP) {
        Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_PROP);
    }

    Math_SmoothStepToS(&self->headRotY, 0, 1, 0x7D0, 0);
    Math_SmoothStepToS(&self->torsoRotY, 0, 1, 0x7D0, 0);

    if (FUN_004cfab0(&self->skeleton.skelAnime)) {
        if (self->deathTimer == 0) {
            if (!Flags_GetSwitch(play, EN_RD_GET_SWITCH_FLAG(self))) {
                Flags_SetSwitch(play, EN_RD_GET_SWITCH_FLAG(self));
            }

            if (self->alpha != 0) {
                if (self->alpha == 120) {
                    EnRd_UpdateParentForOtherRedeads(play, &self->actor, false);
                }
                self->actor.scale.y -= (75.0f / 1000000.0f) * 2.0f / 3.0f;
                self->alpha -= 3;
            } else {
                Actor_Kill(&self->actor);
            }
        } else {
            self->deathTimer--;
        }
    } else if (FUN_004cfac0(&self->skeleton.skelAnime, 29.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_GERUDOFT_DOWN);
    }
}

#ifdef NON_MATCHING
// EnRd_EndClappingOrSquattingDanceWhenPlayerIsClose, with EnRd_SetupStandUp inlined: 16 words off. The 0 stored into
// skeleton.unk_89 and danceEndTimer is kept in r6, where the game sets a register to 0 for each, and the actionFunc
// stores then merge differently. MM3D ends the dance after 15 frames (mm 10).
static void EnRd_SetupStandUp(EnRd* self) {
    self->skeleton.unk_89 = 0;
    FUN_00515538(&self->skeleton.skelAnime, (struct AnimationHeader*)EN_RD_ANIM_STAND_UP, -4.0f);
    self->action = EN_RD_ACTION_STANDING_UP;
    self->actionFunc = EnRd_StandUp;
}

void EnRd_EndClappingOrSquattingDanceWhenPlayerIsClose(EnRd* self, PlayState* play) {
    FUN_004cfab0(&self->skeleton.skelAnime);
    if ((play->gameplayFrames & 0x5F) == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_REDEAD_CRY);
    }

    self->danceEndTimer++;
    if (self->danceEndTimer > 15) {
        if ((EN_RD_GET_TYPE(&self->actor) != EN_RD_TYPE_CRYING) && (!self->isMourning)) {
            EnRd_SetupAttemptPlayerFreeze(self);
        } else {
            EnRd_SetupStandUp(self);
        }
        self->danceEndTimer = 0;
    }
}
#endif
}
