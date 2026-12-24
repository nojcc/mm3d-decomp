/* armcc 5.04 b82 matched TU. */
/* FUN_0024c920 (0x24C920): shrinks a spark until its timer runs out. Written from the game's code. */
#include "unk_44d95c.h"

extern "C" {

void FUN_0024c920(Unk44D95C* self, PlayState* play) {
    self->timer--;
    FUN_0022b650(play, &self->actor.world.pos, self->actor.scale.x * 0.2f);
    if ((s16)self->timer <= 0) {
        Actor_Kill(&self->actor);
    }
}
}
