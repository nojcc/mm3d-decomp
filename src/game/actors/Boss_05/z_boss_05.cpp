/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_05/z_boss_05.c.
 * FUN_002aa398 (0x2AA398) is mm's Boss05_Fragment_Move; the body is unchanged but for `this`, which is `self`, and
 * the timer's index, written as the 0 mm's TIMER_CURRENT_ACTION stands for.
 * FUN_00380c4c (0x380C4C) is mm's Boss05_WalkingHead_Charge with Boss05_WalkingHead_SetupAttack inlined. MM3D's: the
 * sounds are its own ids, the skeleton is updated through FUN_004cfab0 (0x380C64), the morph is FUN_00515538 and the
 * last frame FUN_00240c08 of the same skeleton, both by animation index 0 (0x380CEC, 0x380CF8). */
#include "game/actors/Boss_05/z_boss_05.h"

extern "C" {

void FUN_002aa398(Boss05* self, PlayState* play) {
    Actor_MoveWithGravity(&self->dyna.actor);

    if (self->fragmentState == BIO_BABA_FRAGMENT_STATE_SPAWNED) {
        Actor_UpdateBgCheckInfo(play, &self->dyna.actor, 20.0f, 50.0f, 40.0f,
                                UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40);
        if (self->dyna.actor.bgCheckFlags & BGCHECKFLAG_WATER) {
            self->fragmentState = BIO_BABA_FRAGMENT_STATE_UNDERWATER;
        } else {
            self->fragmentState = BIO_BABA_FRAGMENT_STATE_ABOVE_WATER;
        }
    }

    if (self->fragmentState == BIO_BABA_FRAGMENT_STATE_UNDERWATER) {
        Math_ApproachF(&self->dyna.actor.velocity.y, 1.0f, 1.0f, 0.1f);
        Math_ApproachZeroF(&self->dyna.actor.speed, 0.5f, 0.5f);
        self->dyna.actor.shape.rot.x += self->fragmentAngularVelocity.x;
        self->dyna.actor.shape.rot.y += self->fragmentAngularVelocity.y;

        if (self->timers[0] == 0) {
            Actor_Kill(&self->dyna.actor);
        }
    } else {
        switch (self->fragmentState) {
            case BIO_BABA_FRAGMENT_STATE_ABOVE_WATER:
                self->dyna.actor.velocity.y = Rand_ZeroFloat(3.0f) + 3.0f;
                self->dyna.actor.speed = Rand_CenteredFloat(5.0f) + 5.0f;
                self->dyna.actor.world.rot.y = Rand_ZeroFloat(0x10000);
                self->dyna.actor.gravity = -1.0f;
                self->fragmentState = BIO_BABA_FRAGMENT_STATE_FLYING_THROUGH_AIR;
                break;

            case BIO_BABA_FRAGMENT_STATE_FLYING_THROUGH_AIR:
                Actor_MoveWithGravity(&self->dyna.actor);

                if (self->fragmentPos.y < (self->dyna.actor.floorHeight - 30.0f)) {
                    Actor_Kill(&self->dyna.actor);
                }
                break;

            default:
                break;
        }
    }
}

static void Boss05_WalkingHead_SetupAttack(Boss05* self, PlayState* play) {
    self->actionFunc = FUN_002aa2b4;
    FUN_00515538(&self->skelAnime, 0, 0.0f);
    self->animEndFrame = FUN_00240c08(&self->skelAnime, 0);
    Actor_PlaySfx(&self->dyna.actor, 0x100049F);
}

void FUN_00380c4c(Boss05* self, PlayState* play) {
    Actor_PlaySfx(&self->dyna.actor, 0x100046E);
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachF(&self->dyna.actor.speed, 8.0f, 1.0f, 4.0f);
    Math_ApproachS(&self->dyna.actor.world.rot.y, self->dyna.actor.yawTowardsPlayer, 5, self->walkAngularVelocityY);
    Math_ApproachF(&self->walkAngularVelocityY, 4000.0f, 1.0f, 400.0f);

    if ((self->timers[0] == 0) || (self->dyna.actor.xyzDistToPlayerSq <= SQ(150.0f))) {
        Boss05_WalkingHead_SetupAttack(self, play);
    }
}
}
