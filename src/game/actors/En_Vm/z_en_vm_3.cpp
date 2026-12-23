/* armcc 5.04 b82 matched TU. */
/* FUN_0036a258 (0x36A258): as mm's EnVm_Draw: shows its eye while it is open, and draws the skeleton. Written from the
 * game's code. */
#include "global.h"
#include "game/actors/En_Vm/z_en_vm.h"

extern "C" {

void FUN_0036a258(Actor* thisx, PlayState* play) {
    EnVm* self = (EnVm*)thisx;

    if (self->actionFunc == func_808CCCF0) {
        FUN_0021aa14(self->skelAnime.model, 0);
    }
    if (self->unk_224 == 0.0f) {
        FUN_0021aa14(self->skelAnime.model, 4);
    } else {
        FUN_0021aa04(self->skelAnime.model, 4);
    }
    SkelAnime_DrawOpa(&self->skelAnime, &thisx->modelMtx, (void*)FUN_0028f310, FUN_0028f380, thisx, 0);
}
}
