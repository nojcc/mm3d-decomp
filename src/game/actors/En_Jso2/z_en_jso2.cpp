/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jso2/z_en_jso2.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnJso2_SetupDashAttack
 * is static (MM3D inlines it), the spin steps rot.x by mm's 0x1770 times 2/3 and the dash lasts 60 frames, mm's 40, and
 * the frozen effect ends below an alpha of 90, mm's 60 (30 frames a second). On landing MM3D does not zero speed and
 * velocity.y first, as mm does before the dash setup sets them.
 * EnJso2_SetupJumpBack sets speed and velocity.y before the rest (mm sets them last). EnJso2_Slash rotates a local
 * MtxF with FUN_00226120 (MM3D's Matrix_RotateY on a matrix of the caller's) where mm rotates the matrix stack,
 * and reads it with a static Matrix_MultVecZ of its own; it sets disableBlure before it clears speed.
 * EnJso2_SetupWaitAfterSlash's timers are 30 and 60 (mm's 20 and 40, scaled for 30 frames a second).
 * EnJso2_SetupJumpBack and EnJso2_SetupWaitAfterSlash are static: MM3D inlines them.
 * EnJso2_CirclePlayer copies world.pos.y to targetPos.y with CopyF32. The orbit radius is one local, used for x and z,
 * which loads 200.0f before circlingAngle is stepped.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnJso2_CirclePlayer steps the skeleton at 30 frames a second through FUN_004cfab0 and FUN_004cfac0 and clears speed
 * before the spin setup; EnJso2_SetupSpinBeforeAttack sets speed and velocity.y right after the animation (mm sets them
 * after the action). EnJso2_Teleport turns shape.rot.y by mm's 0x1D4C times 2/3 as a float (5000.0f).
 * EnJso2_SetupSpinAttack sets speed after disableBlure (mm sets it last) and attacks for 23 frames (mm's 15).
 * EnJso2_JumpBack tests the end frame with FUN_0022dc60(&skelAnime, animEndFrame, 2.0f / 3) where mm compares curFrame
 * with animEndFrame; its Rand_S16Offset is FUN_001f7488. EnJso2_SetupDeathCutscene's timer is 45 (mm's 30), and
 * EnJso2_SetupBlowUp's Audio_SetMainBgmVolume is FUN_003b0f04.
 * EnJso2_SetupSpinBeforeAttack, EnJso2_SetupFallFromTeleport, EnJso2_SetupSlash, EnJso2_SetupSpinAttack,
 * EnJso2_SetupDeathCutscene and EnJso2_SetupBlowUp are static: MM3D inlines them. EnJso2_SetupCirclePlayer is called
 * out of line.
 */
#include "game/actors/En_Jso2/z_en_jso2.h"

extern "C" {

#ifdef NON_MATCHING
// 3 words off: the velocity.y > 0.0f test loads velocity.y into s0 and 0.0f into s1, the game the other way round;
// the store order in EnJso2_SetupDashAttack is the game's.
static void EnJso2_SetupDashAttack(EnJso2* self) {
    self->actor.speed = 15.0f;
    self->attackMovementTimer = 60;
    self->actor.velocity.y = 13.0f;
    self->bodyCollider.base.acFlags |= AC_HARD;
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_ENTRY);
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_DASH_2);
    self->action = EN_JSO2_ACTION_DASH_ATTACK;
    self->actionFunc = EnJso2_DashAttack;
}

void EnJso2_SpinBeforeAttack(EnJso2* self, PlayState* play) {
    self->actor.world.rot.x += 0x1770 * 2 / 3;
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xFA0, 0x14);

    if (self->actor.velocity.y > 0.0f) {
        return;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.world.rot.x = 0;
        self->actor.world.rot.y = self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        EnJso2_SetupDashAttack(self);
    }
}
#endif

static void EnJso2_SetupJumpBack(EnJso2* self) {
    EnJso2_ChangeAnim(self, EN_JSO2_ANIM_JUMP_BACK);
    self->actor.speed = 7.0f;
    self->actor.velocity.y = 20.0f;
    self->actor.world.rot.y = -self->actor.world.rot.y;
    self->isTeleporting = false;
    self->action = EN_JSO2_ACTION_JUMP_BACK;
    self->actionFunc = EnJso2_JumpBack;
}

void EnJso2_Stunned(EnJso2* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) {
        if ((self->drawDmgEffAlpha != 0) && (self->drawDmgEffAlpha < 90)) {
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
        }
    }

    if ((self->timer == 0) && (self->drawDmgEffAlpha == 0)) {
        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
            (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_JSO2_BODYPART_MAX, 2, 0.7f, 0.4f);
            self->drawDmgEffAlpha = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        }

        EnJso2_SetupJumpBack(self);
    }
}

// mm's Matrix_MultVecZ, on a matrix of the caller's.
static inline void Matrix_MultVecZ(MtxF* mtx, f32 z, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][2] * z;
    dest->y = mtx->mf[1][3] + mtx->mf[1][2] * z;
    dest->z = mtx->mf[2][3] + mtx->mf[2][2] * z;
}

static void EnJso2_SetupWaitAfterSlash(EnJso2* self) {
    if (self->slashHitSomething) {
        EnJso2_ChangeAnim(self, EN_JSO2_ANIM_SLASH_LOOP);
        self->timer = 30;
    } else {
        EnJso2_ChangeAnim(self, EN_JSO2_ANIM_LOOK_AROUND);
        self->timer = 60;
    }

    self->bodyCollider.base.acFlags &= ~AC_HARD;
    self->action = EN_JSO2_ACTION_WAIT_AFTER_SLASH;
    self->actionFunc = EnJso2_WaitAfterSlash;
}

void EnJso2_Slash(EnJso2* self, PlayState* play) {
    MtxF mtx;
    Vec3f knockbackVelocity;
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    Math_ApproachZeroF(&self->actor.speed, 0.5f, 5.0f);

    if ((play->gameplayFrames % 8) == 0) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 8.0f,
                                 500, 10, true);
    }

    if ((self->rightSwordCollider.base.atFlags & AT_HIT) || (self->leftSwordCollider.base.atFlags & AT_HIT)) {
        self->slashHitSomething = true;
        self->rightSwordCollider.base.atFlags &= ~AT_HIT;
        self->leftSwordCollider.base.atFlags &= ~AT_HIT;
    }

    if ((self->rightSwordCollider.base.atFlags & AT_BOUNCED) || (self->leftSwordCollider.base.atFlags & AT_BOUNCED)) {
        self->rightSwordCollider.base.atFlags &= ~(AT_HIT | AT_BOUNCED);
        self->leftSwordCollider.base.atFlags &= ~(AT_HIT | AT_BOUNCED);
        FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(self->actor.yawTowardsPlayer));
        Matrix_MultVecZ(&mtx, -10.0f, &knockbackVelocity);
        Math_Vec3f_Copy(&self->knockbackVelocity, &knockbackVelocity);
        self->disableBlure = true;
        EnJso2_SetupJumpBack(self);
        return;
    }

    if (curFrame >= self->animEndFrame) {
        self->disableBlure = true;
        self->actor.speed = 0.0f;
        EnJso2_SetupWaitAfterSlash(self);
    }
}

static void EnJso2_SetupSpinBeforeAttack(EnJso2* self) {
    EnJso2_ChangeAnim(self, EN_JSO2_ANIM_DASH_ATTACK);
    self->actor.speed = 10.0f;
    self->actor.velocity.y = 20.0f;
    self->actor.world.rot.y = -self->actor.yawTowardsPlayer;
    self->bodyCollider.base.acFlags |= AC_HARD;
    self->action = EN_JSO2_ACTION_SPIN_BEFORE_ATTACK;
    self->actionFunc = EnJso2_SpinBeforeAttack;
}

void EnJso2_CirclePlayer(EnJso2* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);
    Player* player = GET_PLAYER(play);
    Vec3f targetPos;
    s32 pad;

    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_MOVING);

    if (curFrame < self->animEndFrame) {
        FUN_004cfab0(&self->skelAnime);
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        FUN_004cfab0(&self->skelAnime);
    }

    if (FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3)) {
        if ((play->gameplayFrames % 2) == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_CRYING);
        }
    }

    if (FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_SKIP);
        self->actor.speed = 0.0f;
        if (Rand_ZeroFloat(1.0f) < 0.5f) {
            self->circlingAngularVelocity = -self->circlingAngularVelocity;
        }
    }

    if (self->attackTimer == 0) {
        self->actor.speed = 0.0f;
        EnJso2_SetupSpinBeforeAttack(self);
        return;
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xFA0, 0x14);
    Math_ApproachF(&self->actor.speed, 5.0f, 0.3f, 2.0f);
    // The same radius is used for x and z, so 200.0f is loaded before the angle add.
    f32 radius = 200.0f;

    self->circlingAngle += self->circlingAngularVelocity;
    targetPos.x = (Math_SinS(self->circlingAngle) * radius) + player->actor.world.pos.x;
    CopyF32(&targetPos.y, &self->actor.world.pos.y);
    targetPos.z = (Math_CosS(self->circlingAngle) * radius) + player->actor.world.pos.z;
    Math_SmoothStepToS(&self->actor.world.rot.y, Math_Vec3f_Yaw(&self->actor.world.pos, &targetPos), 0xA, 0xFA0, 0x14);
}

static void EnJso2_SetupFallFromTeleport(EnJso2* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    Math_Vec3f_Copy(&self->actor.world.pos, &player->actor.world.pos);
    self->actor.world.pos.y += 300.0f + BREG(52);
    self->actor.velocity.y = 0.0f;
    self->actor.gravity = BREG(53) + -3.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_FALL);
    self->action = EN_JSO2_ACTION_FALL_FROM_TELEPORT;
    self->actionFunc = EnJso2_FallFromTeleport;
}

void EnJso2_Teleport(EnJso2* self, PlayState* play) {
    self->actor.shape.rot.y -= 0x1D4C * 2.0f / 3;
    Math_ApproachZeroF(&self->scale, 0.3f, 0.01f);
    Math_ApproachZeroF(&self->actor.shape.shadowScale, 0.3f, 3.0f);

    if (self->attackMovementTimer == 0) {
        EnJso2_SetupFallFromTeleport(self, play);
    }
}

static void EnJso2_SetupSlash(EnJso2* self, PlayState* play) {
    EnJso2_ChangeAnim(self, EN_JSO2_ANIM_SLASH_START);
    Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 8.0f, 500,
                             10, true);
    Math_ApproachZeroF(&self->actor.speed, 0.3f, 3.0f);
    self->slashHitSomething = false;
    Actor_PlaySfx(&self->actor, NA_SE_IT_SWORD_SWING_HARD);
    self->action = EN_JSO2_ACTION_SLASH;
    self->bodyCollider.base.acFlags &= ~AC_HARD;
    self->actionFunc = EnJso2_Slash;
}

void EnJso2_FallFromTeleport(EnJso2* self, PlayState* play) {
    Math_ApproachF(&self->scale, 0.042f, 0.3f, 0.03f);
    Math_ApproachF(&self->actor.shape.shadowScale, 17.0f, 0.4f, 4.0f);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->isTeleporting = false;
        self->scale = 0.042f;
        self->actor.shape.shadowScale = 17.0f;
        self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
        EnJso2_SetupSlash(self, play);
    }
}

static void EnJso2_SetupSpinAttack(EnJso2* self) {
    EnJso2_ChangeAnim(self, EN_JSO2_ANIM_SPIN_ATTACK);
    self->slashHitSomething = false;
    Actor_PlaySfx(&self->actor, NA_SE_IT_SWORD_SWING_HARD);
    self->disableBlure = false;
    self->actor.speed = 12.0f;
    self->attackTimer = 23;
    self->action = EN_JSO2_ACTION_SPIN_ATTACK;
    self->actionFunc = EnJso2_SpinAttack;
}

void EnJso2_Damaged(EnJso2* self, PlayState* play) {
    if (self->actor.velocity.y > 0.0f) {
        return;
    }

    if ((self->actor.colorFilterTimer == 0) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        EnJso2_SetupSpinAttack(self);
    }
}

void EnJso2_JumpBack(EnJso2* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xBB8, 0x14);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.speed = 0.0f;
    }

    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3) &&
        (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->actor.world.rot.x = 0;
        self->actor.velocity.y = 0.0f;
        self->actor.speed = 0.0f;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->attackTimer = FUN_001f7488(10, 10);
        EnJso2_SetupCirclePlayer(self, play);
    }
}

static void EnJso2_SetupDeathCutscene(EnJso2* self) {
    self->cutsceneState = EN_JSO2_DEATH_CS_STATE_STARTED;
    self->cutsceneTimer = 0;
    self->subCamId = SUB_CAM_ID_DONE;
    self->actor.flags |= ACTOR_FLAG_FREEZE_EXCEPTION;
    self->timer = 45;
    self->action = EN_JSO2_ACTION_BLOW_UP;
    self->actionFunc = EnJso2_DeathCutscene;
}

static void EnJso2_SetupBlowUp(EnJso2* self) {
    self->cutsceneTimer = 0;
    FUN_003b0f04(0, 10);
    EnJso2_ChangeAnim(self, EN_JSO2_COLLAPSE);
    self->action = EN_JSO2_ACTION_BLOW_UP;
    self->actionFunc = EnJso2_BlowUp;
}

void EnJso2_Dead(EnJso2* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xFA0, 0x14);

    if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
        (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
        if (self->drawDmgEffAlpha != 0) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_JSO2_BODYPART_MAX, 2, 0.7f, 0.4f);
            self->drawDmgEffAlpha = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        } else {
            return;
        }
    }

    if (self->timer == 0) {
        self->subCamFov = self->subCamFovNext = 60.0f;
        if (self->type == EN_JSO2_TYPE_LIGHT_ARROW_ROOM) {
            EnJso2_SetupDeathCutscene(self);
        } else {
            EnJso2_SetupBlowUp(self);
        }
    }
}

void EnJso2_FadeAway(EnJso2* self, PlayState* play) {
    Math_SmoothStepToS(&self->alpha, 0, 1, 15, 50);
    Math_ApproachZeroF(&self->actor.shape.shadowScale, 0.3f, 3.0f);

    if (self->alpha < 2) {
        Actor_Kill(&self->actor);
    }
}
}
