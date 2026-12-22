/* armcc 5.04 b82 matched TU. */
/* FUN_0027af84 (0x27AF84): mm's func_80C0E480: moves the captain back over his start by what he had sunk. Written from
 * the game's code. */
#include "global.h"
#include "z_en_bsb.h"

extern "C" {

void FUN_0027af84(EnBsb* self) {
    if (self->unk_02C0 != 0.0f) {
        if (self->unk_02C0 <= self->actor.world.pos.y) {
            self->unk_02C0 = self->actor.world.pos.y - 40.0f;
        }
        self->unk_02C0 = self->actor.world.pos.y - self->unk_02C0 + self->actor.home.pos.y;
        self->unk_0294 = 3;
        self->alpha = 254;
        self->actionFunc = FUN_0027aff4;
    }
}
}
