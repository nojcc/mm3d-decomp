/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c.
 * EnDinofos_ChooseAction, in its own unit so the matched functions in the other units stay as they are. `this` is
 * `self`.
 * MM3D's: the animations are indices, the walk timer is 3/2 of mm's (30 frames a second), and EnDinofos_SetupSlash
 * clears the speed before the timers. EnDinofos_IsFacingPlayer, EnDinofos_SetupSlash, EnDinofos_SetupChooseJump,
 * EnDinofos_SetupWalk and EnDinofos_SetupTurnToPlayer are static: MM3D inlines them. */
#include "game/actors/En_Dinofos/z_en_dinofos.h"

extern "C" {

static void EnDinofos_SetupSlash(EnDinofos* self) {
    FUN_0050f550(&self->skelAnime, EN_DINOFOS_ANIM_ATTACK);
    self->knifeCollider.base.atFlags &= ~AT_BOUNCED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_RIZA_CRY);
    self->actor.speed = 0.0f;
    self->attackTimer = 0;
    self->timer2 = -1;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnDinofos_Slash;
}
static void EnDinofos_SetupWalk(EnDinofos* self, PlayState* play) {
    f32 targetDist;

    if (self->actionFunc != EnDinofos_Walk) {
        Animation_MorphToLoop(&self->skelAnime, EN_DINOFOS_ANIM_WALK, -4.0f);
        if (Actor_OtherIsTargeted(play, &self->actor)) {
            targetDist = 170.0f;
        } else {
            targetDist = 70.0f;
        }
        if (self->actor.xzDistToPlayer <= targetDist) {
            self->actor.speed = -3.5f;
        } else {
            self->actor.speed = 3.5f;
        }
    }

    self->walkTimer = ((s32)Rand_ZeroFloat(10.0f) + 20) * 3.0f / 2.0f + 0.5f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = EnDinofos_Walk;
}
static void EnDinofos_SetupTurnToPlayer(EnDinofos* self) {
    if (self->actionFunc != EnDinofos_TurnToPlayer) {
        Animation_MorphToLoop(&self->skelAnime, EN_DINOFOS_ANIM_WALK, -4.0f);
        self->actor.speed = 0.0f;
    }

    if (BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.shape.rot.y) > 0) {
        self->targetRotY = BINANG_ADD(self->actor.shape.rot.y, 0x4000);
    } else {
        self->targetRotY = BINANG_SUB(self->actor.shape.rot.y, 0x4000);
    }

    self->actor.world.rot.y = self->actor.shape.rot.y;
    EnDinofos_EnableBumperCollision(self);
    self->actionFunc = EnDinofos_TurnToPlayer;
}
void EnDinofos_ChooseAction(EnDinofos* self, PlayState* play) {
    if (EnDinofos_IsFacingPlayer(self)) {
        if (self->actor.xzDistToPlayer < 100.0f) {
            if (!Actor_OtherIsTargeted(play, &self->actor) &&
                (((self->actionFunc != EnDinofos_Slash) && (Rand_ZeroOne() > 0.35f)) ||
                 ((self->actionFunc == EnDinofos_Slash) && (Rand_ZeroOne() > 0.8f)))) {
                EnDinofos_SetupSlash(self);
            } else {
                EnDinofos_SetupCircleAroundPlayer(self, play);
            }
        } else if ((self->actor.xzDistToPlayer < 260.0f) && (self->actor.xzDistToPlayer > 180.0f)) {
            if (((self->actionFunc != EnDinofos_Land) && (Rand_ZeroOne() < 0.1f)) ||
                ((self->actionFunc == EnDinofos_Land) && (Rand_ZeroOne() < 0.05f))) {
                EnDinofos_SetupChooseJump(self, DINOFOS_JUMP_TYPE_FORWARD);
            } else {
                EnDinofos_SetupCircleAroundPlayer(self, play);
            }
        } else if (Rand_ZeroOne() < 0.8f) {
            EnDinofos_SetupWalk(self, play);
        } else {
            EnDinofos_SetupCircleAroundPlayer(self, play);
        }
    } else if (Rand_ZeroOne() < 0.6f) {
        EnDinofos_SetupTurnToPlayer(self);
    } else {
        EnDinofos_SetupIdle(self);
    }
}
}
