/* armcc 5.04 b82 matched TU. */
/* FUN_00357f90 (0x357F90): starts the animation 22 when the player is near while the animation 18 plays, then goes on
 * with FUN_003cea40. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Gg2/z_en_gg2.h"

extern "C" {

void FUN_00357f90(EnGg2* self, PlayState* play) {
    if (self->actor.xzDistToPlayer < 100.0f && (self->actor.flags & 0x80)) {
        if (self->skelAnime.unk_3C.animation == (AnimationHeader*)18) {
            Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGg2AnimationInfo, 22);
        }
        self->actionFunc = FUN_003cea40;
    }
}
}
