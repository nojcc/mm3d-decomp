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
}
