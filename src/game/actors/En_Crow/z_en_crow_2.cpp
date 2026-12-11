/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Crow/z_en_crow.c.
 * EnCrow_TurnAway in its own unit: EnCrow_SetupFlyIdle is static in z_en_crow.cpp, where EnCrow_Respawn inlines it,
 * and this function calls it out of line. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Crow/z_en_crow.h"

extern "C" {

// Out of line here. z_en_crow.cpp keeps a static copy, which EnCrow_Respawn inlines.
void EnCrow_SetupFlyIdle(EnCrow* self); // 0x2C2EB4

void EnCrow_TurnAway(EnCrow* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->yawTarget = self->actor.wallYaw;
    } else {
        self->yawTarget = self->actor.yawTowardsPlayer + 0x8000;
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->yawTarget, 3, 0xC00, 0xC0);
    Math_SmoothStepToS(&self->actor.shape.rot.x, self->pitchTarget, 5, 0x100, 0x10);

    if (self->timer != 0) {
        self->timer--;
    }

    if (self->timer == 0) {
        EnCrow_SetupFlyIdle(self);
    }
}
}
