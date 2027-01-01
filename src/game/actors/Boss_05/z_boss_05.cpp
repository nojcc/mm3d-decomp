/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_05/z_boss_05.c.
 * FUN_002aa398 (0x2AA398) is mm's Boss05_Fragment_Move; the body is unchanged but for `this`, which is `self`, and
 * the timer's index, written as the 0 mm's TIMER_CURRENT_ACTION stands for. */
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
}
