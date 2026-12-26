/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bb/z_en_bb.c.
 * EnBb_SetupFlyIdle, in its own unit so the matched functions in the other units stay as they are. `this` is
 * `self`.
 * MM3D's: the attack timer is 60 (mm 40), the fly timer is 3/2 of mm's and the random turn 2/3 of it (30 frames a
 * second), and the flying animation is an index. */
#include "game/actors/En_Bb/z_en_bb.h"

extern "C" {

void EnBb_SetupFlyIdle(EnBb* self) {
    if (self->actionFunc != EnBb_FlyIdle) {
        FUN_00512ba4(&self->skelAnime, 0);
    }

    if (self->actionFunc == EnBb_Attack) {
        self->attackWaitTimer = 60;
    } else {
        self->attackWaitTimer = 0;
    }

    self->timer = ((s32)Rand_ZeroFloat(20.0f) + 40) * 3.0f / 2.0f + 0.5f;
    self->actor.gravity = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->flyHeightMod = (Math_CosS(self->bobPhase) * 10.0f) + 30.0f;
    self->targetYRotation = FUN_004e81c4(&self->actor, &self->actor.home.pos);

    if ((self->actor.xzDistToPlayer < (self->attackRange + 120.0f)) ||
        (FUN_00503b04(&self->actor, &self->actor.home.pos) < 300.0f)) {
        self->targetYRotation += (s16)STEP_30FPS((s32)Rand_Next() >> 0x11);
    }

    self->collider.base.atFlags |= AT_ON;
    self->maxSpeed = Rand_ZeroFloat(1.5f) + 1.0f;
    self->actionFunc = EnBb_FlyIdle;
}
}
