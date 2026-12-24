/* armcc 5.04 b82 matched TU. */
/* FUN_0030f338 (0x30F338): waits for the player to come within 120, turning to face away until then. Written from the
 * game's code. */
#include "global.h"
#include "unk_30f384.h"

extern "C" {

void FUN_0030f338(Unk30F384* self, PlayState* play) {
    if (self->actor.xzDistToPlayer < 120.0f) {
        self->actionFunc = FUN_00341f54;
    } else if (Math_ScaledStepToS(&self->actor.world.rot.y, -0x1800, 0x100)) {
        self->actionFunc = FUN_0030f384;
    }
}
}
