/* armcc 5.04 b82 matched TU. */
/* FUN_0048021c (0x48021C): moves to its target and starts FUN_00480414 when it is there or its timer runs out.
 * FUN_0045c348 (0x45C348): stops its hit push when the timer runs out, and sinks once it leaves the sand. Written
 * from the game's code. */
#include "global.h"
#include "game/actors/En_Neo_Reeba/z_en_neo_reeba.h"

extern "C" {

void FUN_0048021c(EnNeoReeba* self, PlayState* play) {
    f32 dist = Math_Vec3f_StepToXZ(&self->actor.world.pos, &self->targetPos, self->actor.speed);

    if (dist < 2.0f) {
        FUN_00480414(self);
    }
    if (self->actionTimer != 0) {
        self->actionTimer--;
    } else {
        FUN_00480414(self);
    }
}

void FUN_0045c348(EnNeoReeba* self, PlayState* play) {
    if (self->stunTimer > 0) {
        self->stunTimer--;
    } else {
        self->drawEffectAlpha = 0.0f;
        self->drawEffectScale = 0.0f;
    }
    if (self->actor.colorFilterTimer == 0) {
        self->stunTimer = 0;
        FUN_00480414(self);
    }
}
}
