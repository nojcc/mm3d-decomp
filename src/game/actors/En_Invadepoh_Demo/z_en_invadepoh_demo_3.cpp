/* armcc 5.04 b82 matched TU. */
/* FUN_00592814 (0x592814): the cow tail's action: updates the skeleton, and removes the actor once its parent is
 * gone. Written from the game's code. */
#include "game/actors/En_Invadepoh_Demo/z_en_invadepoh_demo.h"

extern "C" {

void FUN_00592814(EnInvadepohDemo* self, PlayState* play) {
    if (self->actor.parent == NULL) {
        Actor_Kill(&self->actor);
        return;
    }

    FUN_004cfab0(&self->skelAnime);
}
}
