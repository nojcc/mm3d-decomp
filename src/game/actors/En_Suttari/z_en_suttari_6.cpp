/* armcc 5.04 b82 matched TU. */
/* func_80BACE4C (0x2B16B8): stops the thief once 100 away from the player; puts it back where it stood when it leaves
 * the floor. Written from the game's code. */
#include "z_en_suttari.h"

extern "C" {

void func_80BACE4C(EnSuttari* self, PlayState* play) {
    if (self->actor.xzDistToPlayer > 100.0f) {
        self->actionFunc = func_80BACBB0;
    }
    self->unk_B30 = 1;
    if (self->actor.world.pos.y != self->actor.floorHeight || !(self->actor.bgCheckFlags & 1)) {
        CopyF32(&self->actor.world.pos.x, &self->unk_B24.x);
        CopyF32(&self->actor.world.pos.y, &self->unk_B24.y);
        CopyF32(&self->actor.world.pos.z, &self->unk_B24.z);
    }
}
}
