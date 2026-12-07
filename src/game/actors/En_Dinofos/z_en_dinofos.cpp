/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d;
 * EnDinofos_IsFacingPlayer is static here because MM3D inlines it, and subtracts the sum of
 * the head and body yaw where mm subtracts each in turn (both inlined copies in the game do). */
#include "game/actors/En_Dinofos/z_en_dinofos.h"

extern "C" {

static s32 EnDinofos_IsFacingPlayer(EnDinofos* self) {
    s16 angleToPlayer = self->actor.yawTowardsPlayer - (self->headRotY + self->actor.shape.rot.y);

    if (ABS_ALT(angleToPlayer) < 0x3000) {
        return true;
    }
    return false;
}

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

    if ((self->actor.velocity.y < 0.0f) && (self->skelAnime.animation == EN_DINOFOS_ANIM_JUMP)) {
        self->knifeCollider.base.atFlags |= AT_ON;
        self->bodyAndFireCollider.base.acFlags |= AC_ON;
        FUN_0046bf8c(&self->skelAnime, EN_DINOFOS_ANIM_ATTACK, 1.0f, 7.0f, 13.0f, ANIMMODE_ONCE, -2.0f);
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->knifeCollider.base.atFlags &= ~AT_ON;
        EnDinofos_SetupLand(self);
    }
}
}
