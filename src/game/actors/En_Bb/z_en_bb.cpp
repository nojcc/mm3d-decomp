/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bb/z_en_bb.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnBb_Down bounces
 * back up at 0.8 of its fall speed (mm: 0.7), updates the skeleton with FUN_004cfab0 and checks frame 5 with
 * FUN_004cfac0. EnBb_CheckForWall is static and inlined.
 */
#include "game/actors/En_Bb/z_en_bb.h"

extern "C" {

static void EnBb_CheckForWall(EnBb* self) {
    s16 yawDiff;

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        yawDiff = self->actor.shape.rot.y - self->actor.wallYaw;
        if (ABS_ALT(yawDiff) > 0x4000) {
            self->actor.shape.rot.y = ((self->actor.wallYaw * 2) - self->actor.shape.rot.y) - 0x8000;
        }

        self->targetYRotation = self->actor.shape.rot.y;
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_WALL;
    }
}

void EnBb_Down(EnBb* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    EnBb_CheckForWall(self);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_ATTACK);
        if (self->timer == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_UP);
            EnBb_SetupFlyIdle(self);
            return;
        }

        if (self->actor.velocity.y < -14.0f) {
            self->actor.velocity.y *= -0.8f;
        } else {
            self->actor.velocity.y = 10.0f;
        }

        self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, 7.0f, 2, 2.0f, 0, 0, false);
        Math_ScaledStepToS(&self->actor.shape.rot.y, BINANG_ADD(self->actor.yawTowardsPlayer, 0x8000), 0xBB8);
    }

    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLE_WING);
    }

    if (self->timer > 0) {
        self->timer--;
    }
}

void EnBb_Revive(EnBb* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    self->actor.shape.rot.y += 0x1F00;

    if (Math_StepToF(&self->actor.scale.x, 0.01f, 0.0005f)) {
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->collider.base.acFlags |= AC_ON;
        self->collider.base.atFlags |= AT_ON;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        EnBb_SetupFlyIdle(self);
    }

    self->actor.scale.z = self->actor.scale.x;
    self->actor.scale.y = ((0.01f - self->actor.scale.x) * 0.5f) + 0.01f;
}

} // extern "C"
