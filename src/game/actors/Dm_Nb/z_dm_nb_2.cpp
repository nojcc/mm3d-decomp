/* armcc 5.04 b82 matched TU. */
/* FUN_0034f880 (0x34F880): as mm's DmNb_Update: runs its action, updates the skeleton and checks the floor. Written
 * from the game's code. */
#include "game/actors/Dm_Nb/z_dm_nb.h"

extern "C" {

void FUN_0034f880(Actor* thisx, PlayState* play2) {
    DmNb* self = (DmNb*)thisx;
    PlayState* play = play2;

    self->actionFunc(self, play);
    SkelAnime_Update(&self->skelAnime);
    Actor_UpdateBgCheckInfo(play, &self->actor, 30.0f, 12.0f, 0.0f, 4);
}
}
