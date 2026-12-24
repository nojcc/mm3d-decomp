/* armcc 5.04 b82 matched TU. */
/* EnGb2_Draw (0x39922C): draws the actor at the alpha in unk_28A. Written from the game's code. */
#include "z_en_gb2.h"

void EnGb2_Draw(Actor* thisx, PlayState* play) {
    EnGb2* self = (EnGb2*)thisx;

    FUN_002c0df0(self, 4, 2, 1.0f, 1.0f, 1.0f, self->unk_28A / 255.0f);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002ef588,
                      (SkelAnimePostLimbDrawMtx)FUN_002bbd5c, &self->actor, 0);
}
