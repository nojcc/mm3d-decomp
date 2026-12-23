/* armcc 5.04 b82 matched TU. */
/* EnKame_DrawSpikedSnapper (0x4CB1B0): sets the frame of its eyes and draws the skeleton of its spiked form. Written
 * from the game's code. */
#include "game/actors/En_Kame/z_en_kame.h"

extern "C" {

void EnKame_DrawSpikedSnapper(Actor* thisx, PlayState* play) {
    EnKame* self = (EnKame*)thisx;

    self->faceAnims.FUN_0021b124(0, self->eyeIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->spikedSnapperSkelAnime, &self->actor.modelMtx, (void*)FUN_0043fd08, NULL, &self->actor, 0);
}
}
