/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_01/z_boss_01.c.
 * FUN_002c1848 (0x2C1848), an action that Boss01_Wait sets (0x572EC4) and mm does not have: Boss01_Run, but at the
 * player with a turn scale of 5 (0x2C18BC; mm's 0xA), at speed 15 (0x2C18D0; mm's 12), and until he is within 200
 * (0x2C18E0) or the time is up. The skeleton is updated after the frame tests (0x2C18B0),
 * velocity.y and swordAndShieldCollisionEnabled are not set, and Boss01_SetupWait gets 0 (0x2C18FC). `this` is `self`.
 * The sound 0x1000999 has no name with evidence. */
#include "game/actors/Boss_01/z_boss_01.h"

#define TIMER_CURRENT_ACTION 0

extern "C" {

void FUN_002c1848(Boss01* self, PlayState* play) {
    self->lookAtPlayer = true;

    if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
        (FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 16.0f, 2.0f / 3))) {
        Actor_PlaySfx(&self->actor, 0x1000999);
    }

    FUN_004cfab0(&self->skelAnime);
    Math_ApproachS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000);
    Math_ApproachF(&self->actor.speed, 15.0f, 1.0f, 3.0f);

    if ((self->actor.xzDistToPlayer < 200.0f) || (self->timers[TIMER_CURRENT_ACTION] == 0)) {
        Boss01_SetupWait(self, play, 0);
    }

    Boss01_SpawnDustAtFeet(self, play, 3);
    self->swordState = ODOLWA_SWORD_STATE_ACTIVE;
}
}
