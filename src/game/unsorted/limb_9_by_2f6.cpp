/* armcc 5.04 b82 matched TU. */
/* FUN_00318768 (0x318768): turns the limb 9 by the angle at +0x2F6. Written from the game's code. */
#include "game/actors/En_Sob1/z_en_sob1.h"

extern "C" {

s32 FUN_00318768(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnSob1* self = (EnSob1*)thisx;

    if (limbIndex == 9) {
        FUN_0021e974(mtx, MTXMODE_APPLY, BINANG_TO_RAD(self->unk_2F6));
    }
    return 0;
}
}
