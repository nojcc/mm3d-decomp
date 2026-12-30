/* armcc 5.04 b82 matched TU. */
/* FUN_004ae7b0 (0x4AE7B0): clears bit 0 of Twinmold's flags and kills it when its first timer is 0. Written from the
 * game's code. */
#include "game/actors/Boss_02/z_boss_02.h"

extern "C" {

void FUN_004ae7b0(Boss02* self) {
    self->actor.flags &= ~1;
    if (self->unk_1FE[0] == 0) {
        Actor_Kill(&self->actor);
    }
}
}
