/* armcc 5.04 b82 matched TU. */
/* FUN_0029839c (0x29839C): as mm's EnHg_ReactToHit: once the animation ends, waits to chase the player. Written from
 * the game's code. */
#include "global.h"
#include "game/actors/En_Hg/z_en_hg.h"

extern "C" {

void FUN_0029839c(EnHg* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        FUN_0043f6ec(&self->actor, &self->skelAnime, sEnHgAnimationInfo, 0);
        self->actionFunc = EnHg_ChasePlayerWait;
    }
}
}
