/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Firefly/z_en_firefly.c.
 * EnFirefly_FlyAway, in its own unit: z_en_firefly.cpp defines EnFirefly_SetupFlyIdle, which this calls.
 * The speed steps to 2.0f (mm's 3.0f). The altitude test is world.pos.y > maxAltitude (mm's maxAltitude < world.pos.y).
 * The yaw toward home is FUN_004e81c4 (mm's Actor_WorldYawTowardPoint). */
#include "game/actors/En_Firefly/z_en_firefly.h"

extern "C" {

void EnFirefly_FlyAway(EnFirefly* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);

    if (self->timer != 0) {
        self->timer--;
    }

    if (((fabsf(self->actor.world.pos.y - self->maxAltitude) < 10.0f) &&
         (Math_Vec3f_DistXZ(&self->actor.world.pos, &self->actor.home.pos) < 20.0f)) ||
        (self->timer == 0)) {
        EnFirefly_SetupFlyIdle(self);
        return;
    }

    Math_StepToF(&self->actor.speed, 2.0f, 0.3f);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->pitchTarget = 0x954;
    } else if ((self->actor.bgCheckFlags & BGCHECKFLAG_CEILING) || (self->actor.world.pos.y > self->maxAltitude)) {
        self->pitchTarget = 0x2154;
    } else {
        self->pitchTarget = 0x954;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.wallYaw, 2, 0xC00, 0x300);
    } else {
        Math_ScaledStepToS(&self->actor.shape.rot.y, FUN_004e81c4(&self->actor, &self->actor.home.pos), 0x300);
    }

    Math_ScaledStepToS(&self->actor.shape.rot.x, self->pitchTarget, 0x100);
}
}
