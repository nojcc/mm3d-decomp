/* armcc 5.04 b82 matched TU. */
/* FUN_00456990 (0x456990): as mm's EnDodongo_Draw: draws the skeleton and its damage effects. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/En_Dodongo/z_en_dodongo.h"

extern "C" {

void FUN_00456990(EnDodongo* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_0040fe44, FUN_0040fff4, &self->actor, 0);
    FUN_0043f288(play, &self->actor, &self->actor.modelMtx, self->bodyPartsPos, 9,
                 self->drawDmgEffScale * self->unk_334, self->drawDmgEffFrozenSteamScale * self->unk_334,
                 self->drawDmgEffAlpha, self->drawDmgEffType);
}
}
