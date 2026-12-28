/* armcc 5.04 b82 matched TU. */
/* FUN_004d9dac (0x4D9DAC): sets the frames of its eyes and mouth and draws the skeleton. FUN_004d9e1c (0x4D9E1C):
 * sets the frames of its eyes and mouth and draws the skeleton. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Invadepoh/z_en_invadepoh.h"

extern "C" {

void FUN_004d9dac(EnInvadepoh* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->modelInfo.eyeAnim.curTexIndex);
    self->faceAnims.FUN_0021b124(1, self->modelInfo.mouthAnim.curTexIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004c31c4,
                      (SkelAnimePostLimbDrawMtx)FUN_004acd0c, &self->actor, 0);
}

void FUN_004d9e1c(EnInvadepoh* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, self->modelInfo.eyeAnim.curTexIndex);
    self->faceAnims.FUN_0021b124(1, self->modelInfo.mouthAnim.curTexIndex);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_004c328c, FUN_004acd30, &self->actor, 0);
}
}
