/* armcc 5.04 b82 matched TU. */
/* FUN_003d62a4 (0x3D62A4): as mm's EnTite_Draw: draws the skeleton and its damage effects, but not while it hides.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/En_Tite/z_en_tite.h"

extern "C" {

void FUN_003d62a4(Actor* thisx, PlayState* play) {
    EnTite* self = (EnTite*)thisx;

    if (self->actionFunc != func_80895AC0 && self->actionFunc != func_80895D08) {
        SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, NULL, EnTite_PostLimbDraw, thisx, 0);
        FUN_0043f288(play, thisx, &thisx->modelMtx, self->bodyPartsPos, 9, self->drawDmgEffScale,
                     self->drawDmgEffFrozenSteamScale, self->drawDmgEffAlpha, self->drawDmgEffType);
    }
}
}
