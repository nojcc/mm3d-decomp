/* armcc 5.04 b82 matched TU. */
/* EnSyatekiWf_Draw (0x4BC028): sets the frame of its eyes from a table and draws the skeleton. Written from the game's
 * code. */
#include "game/actors/En_Syateki_Wf/z_en_syateki_wf.h"

extern "C" {

void EnSyatekiWf_Draw(Actor* thisx, PlayState* play) {
    EnSyatekiWf* self = (EnSyatekiWf*)thisx;

    self->faceAnims.FUN_0021b124(0, D_00684AB4[self->eyeIndex]);
    self->faceAnims.FUN_0021b098(play);
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_00419fe0, &self->actor, 0);
}
}
