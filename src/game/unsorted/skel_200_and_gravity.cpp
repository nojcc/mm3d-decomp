/* armcc 5.04 b82 matched TU. */
/* FUN_0021296c (0x21296C), mm's func_80A979F4 of En_Az: updates the skeleton, then moves the actor with gravity.
 * Written from the game's code. */
#include "game/actors/En_Az/z_en_az.h"

extern "C" {

void FUN_0021296c(EnAz* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Actor_MoveWithGravity(&self->actor);
}
}
