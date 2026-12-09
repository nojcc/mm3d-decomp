/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Niw/z_en_niw.c:
 * EnNiw_Swimming, which MM3D has call EnNiw_SpawnAttackNiw (z_en_niw.cpp) out of line; in one unit with it, armcc
 * inlines it. Bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - EnNiw_Swimming: swimRippleTimer 45 (mm's 30) and runAwayTimer 150 (100), x1.5 for 30 fps; on landing it zeroes
 *   velocity.y first (mm: last).
 * - EnNiw_SetupRunAway is static (MM3D inlines it): the animation is an index (NIW_SKELANIM_RUN_AWAY, mm's
 *   gNiwIdleAnim), Animation_GetLastFrame takes the skeleton (FUN_00240c08) and Animation_Change is FUN_0046bf8c; it
 *   sets speed before niwState and actionFunc (mm sets it last).
 */
#include "game/actors/En_Niw/z_en_niw.h"

extern "C" {

static void EnNiw_SetupRunAway(EnNiw* self) {
    FUN_0046bf8c(&self->skelAnime, NIW_SKELANIM_RUN_AWAY, 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, NIW_SKELANIM_RUN_AWAY), ANIMMODE_LOOP, -10.0f);
    self->isRunningRight = Rand_ZeroFloat(1.99f);
    self->actor.speed = 4.0f;
    self->niwState = NIW_STATE_RUNNING;
    self->actionFunc = EnNiw_RunAway;
}

void EnNiw_Swimming(EnNiw* self, PlayState* play) {
    Vec3f ripplePos;

    // even if hitting water, keep calling for reinforcements
    // this should just be in update
    if (self->isStormActive) {
        EnNiw_SpawnAttackNiw(self, play); // spawn attack niw
    }

    self->actor.speed = 2.0f;
    if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER) {
        self->actor.gravity = 0.0f;
        if (self->actor.depthInWater > 15.0f) {
            self->actor.world.pos.y += 2.0f;
        }
        if (self->swimRippleTimer == 0) {
            self->swimRippleTimer = 45;
            Math_Vec3f_Copy(&ripplePos, &self->actor.world.pos);
            ripplePos.y += self->actor.depthInWater;

            EffectSsGRipple_Spawn(play, &ripplePos, 100, 500, 30);
        }
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            self->actor.velocity.y = 10.0f; // fly up in straight line
            self->actor.speed = 1.0f;
        }
    } else {
        self->actor.gravity = -2.0f;
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            self->actor.velocity.y = 10.0f; // fly up in straight line
            self->actor.speed = 1.0f;
            self->actor.gravity = 0.0f;
        } else {
            self->actor.speed = 4.0f;
        }

        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->actor.velocity.y = 0.0f;
            self->actor.gravity = -2.0f;
            self->runAwayTimer = 150;
            self->swimRippleTimer = 0;
            if (!self->isStormActive) {
                EnNiw_SetupRunAway(self);
            } else {
                self->niwState = NIW_STATE_ANGRY3;
                self->actionFunc = EnNiw_CuccoStorm;
            }
        }
    }

    EnNiw_AnimateWingHead(self, play, NIW_ANIM_PECKING_AND_WAVING);
}
}
