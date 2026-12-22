/* armcc 5.04 b82 matched TU. */
/* FUN_00561390 (0x561390): slides open with its sound until it reaches its place, then stops with another. Written from
 * the game's code. */
#include "game/actors/Bg_Keikoku_Saku/z_bg_keikoku_saku.h"

extern "C" {

void FUN_00561390(BgKeikokuSaku* self, PlayState* play) {
    Actor_PlaySfx(&self->dyna.actor, 0x10002BD);
    self->dyna.actor.world.pos.z -= (BREG(8) + 2.0f) * 2.0f * (1.0f / 3.0f);
    if (self->dyna.actor.world.pos.z < BREG(9) + 2660.0f) {
        Actor_PlaySfx(&self->dyna.actor, 0x1000264);
        self->timer = 45;
        self->actionFunc = FUN_005664e4;
    }
}
}
