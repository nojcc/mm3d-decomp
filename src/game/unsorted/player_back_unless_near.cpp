/* armcc 5.04 b82 matched TU. */
/* FUN_0023ffec (0x23FFEC): hides, unless the player is near. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0023ffec(Player* self, PlayState* play) {
    s32 done = PlayerAnimation_Update(play, &self->skelAnime);

    if (!FUN_001dde28(play, self, D_0068DFEA, true) && done != 0) {
        FUN_0023fe44(self, play);
    }
}
}
