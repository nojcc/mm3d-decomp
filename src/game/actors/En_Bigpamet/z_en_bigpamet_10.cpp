/* armcc 5.04 b82 matched TU. */
/* FUN_00478754 (0x478754): sets the frame of the snapper's face, draws the snapper and calls func_80A292A8. Written
 * from the game's code. */
#include "global.h"
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

extern "C" {

void FUN_00478754(EnBigpamet* self, PlayState* play) {
    self->faceAnims.FUN_0021b124(0, D_0067107C[self->unk_CCC]);
    SkelAnime_DrawOpa(&self->snapperSkelAnime, &self->actor.modelMtx, (void*)FUN_003b66b4, FUN_003b67f0, &self->actor,
                      0);
    func_80A292A8(self, play);
}
}
