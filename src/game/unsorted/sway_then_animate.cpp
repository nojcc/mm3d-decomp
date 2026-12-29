/* armcc 5.04 b82 matched TU. */
/* FUN_0037837c (0x37837C, mm's func_8095C258): the owl sways for its timer, then plays the second animation. Written
 * from the game's code. */
#include "game/actors/En_Owl/z_en_owl.h"

extern "C" {

void FUN_0037837c(EnOwl* self) {
    FUN_004cfab0(self->curSkelAnime);
    if (self->unk_3EA > 0) {
        self->unk_3EA--;
        self->actor.shape.rot.z = Math_SinS(self->unk_3EA * 0x333) * 1000.0f;
    } else {
        self->unk_414 = FUN_00411e94;
        self->unk_3EA = 9;
        FUN_0046bf8c(self->curSkelAnime, (struct AnimationHeader*)1, 1.0f, 0.0f,
                     FUN_00240c08(self->curSkelAnime, (struct AnimationHeader*)1), 2, 5.0f);
    }
}
}
