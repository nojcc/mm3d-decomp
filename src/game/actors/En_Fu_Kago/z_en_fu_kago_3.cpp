/* armcc 5.04 b82 matched TU. */
/* FUN_003fa874 (0x3FA874): removes its floor and frees its seven models. Written from the game's code. */
#include "game/actors/En_Fu_Kago/z_en_fu_kago.h"

extern "C" {

void FUN_003fa874(Actor* thisx, PlayState* play) {
    EnFuKago* self = (EnFuKago*)thisx;
    s32 i;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(thisx, &self->model, NULL);
    for (i = 0; i < 6; i++) {
        FUN_004d196c(thisx, &self->models[i], NULL);
    }
}
}
