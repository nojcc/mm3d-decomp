/* armcc 5.04 b82 matched TU. */
/* FUN_0044e360 (0x44E360): turns Twinmold around and draws its skeleton, outside of some of the game's states.
 * Written from the game's code. */
#include "game/actors/Boss_02/z_boss_02.h"
#include "copy_vec3f.h"

extern "C" {

void FUN_0044e360(Actor* thisx, PlayState* play) {
    Boss02* self = (Boss02*)thisx;

    if (self->unk_5E2C >= 0 && play->sTwinmoldBattleHandler->giantsMaskCsState == 0 &&
        (FUN_0023d63c(play) == 0 || FUN_0023d63c(play) == 3 || self->unk_90D4)) {
        FUN_00226120(&thisx->modelMtx, 1, M_PIf);
        CopyVec3f(&thisx->focus.pos, &thisx->world.pos);
        SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, NULL, FUN_004131f0, thisx, 0);
    }
}
}
