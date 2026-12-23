/* armcc 5.04 b82 matched TU. */
/* FUN_004aec7c (0x4AEC7C): rolls until it hits something, then breaks. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Hakurock/z_en_hakurock.h"

extern "C" {

void FUN_004aec7c(EnHakurock* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer--;
    }
    self->actor.shape.rot.x += (s16)(self->actor.speed * 256.0f);
    if ((self->collider.base.atFlags & AT_HIT) || ((self->timer == 0) && (self->collider.base.ocFlags1 & OC1_HIT)) ||
        (self->actor.bgCheckFlags & 8)) {
        Actor_PlaySfx(&self->actor, 0x10002A8);
        EnHakurock_SpawnEffect(self, 0, play);
        EnHakurock_SetupWaitForSignal(self);
    }
}
}
