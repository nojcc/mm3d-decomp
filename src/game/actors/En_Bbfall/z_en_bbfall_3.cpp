/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bbfall/z_en_bbfall.c.
 * EnBbfall_SetupWaitForPlayer in its own unit: z_en_bbfall.cpp calls it, so defining it there would inline it.
 * MM3D's: the attack loop is FUN_00512ba4 of index 1, and both flame scales are 0.8 (mm's flameScaleX is 1.0).
 * The zeroes are stored speed, colorFilterTimer, gravity, isBgCheckCollisionEnabled, velocity.y
 * (mm: the timer, the flag, then speed, gravity and velocity.y). */
#include "game/actors/En_Bbfall/z_en_bbfall.h"

extern "C" {

void EnBbfall_SetupWaitForPlayer(EnBbfall* self) {
    s32 i;

    FUN_00512ba4(&self->skelAnime, 1);
    self->collider.base.atFlags &= ~AT_ON;
    self->collider.base.acFlags &= ~AC_ON;
    self->collider.base.ocFlags1 &= ~OC1_ON;
    self->flameScaleY = 0.8f;
    self->flameScaleX = 0.8f;
    self->flameOpacity = 255;
    self->actor.colChkInfo.health = sEnBbfallColChkInfoInit.health;
    self->actor.speed = 0.0f;
    self->actor.colorFilterTimer = 0;
    self->actor.gravity = 0.0f;
    self->isBgCheckCollisionEnabled = false;
    self->actor.velocity.y = 0.0f;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    self->actor.world.pos.y -= 90.0f;
    for (i = 0; i < 6; i++) {
        Math_Vec3f_Copy(&self->flamePos[i], &self->actor.world.pos);
        self->flamePos[i].y -= 47.0f;
    }

    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = EnBbfall_WaitForPlayer;
}
}
