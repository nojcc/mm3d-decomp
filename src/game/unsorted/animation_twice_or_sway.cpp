/* armcc 5.04 b82 matched TU. */
/* FUN_00411e94 (0x411E94, mm's func_8095C328): repeats the owl's animation while unk_3EA counts down, then plays the
 * third and starts to sway.
 * Written from the game's code. */
#include "game/actors/En_Owl/z_en_owl.h"

extern "C" {

void FUN_00411e94(EnOwl* self) {
    if (SkelAnime_Update(self->curSkelAnime)) {
        if (self->unk_3EA > 0) {
            self->unk_3EA--;
            FUN_0046bf8c(self->curSkelAnime, self->curSkelAnime->unk_3C.animation, 1.0f, 0.0f,
                         FUN_00240c08(self->curSkelAnime, self->curSkelAnime->unk_3C.animation), 2, 0.0f);
        } else {
            self->unk_3EA = 240;
            self->unk_414 = FUN_0037837c;
            FUN_0046bf8c(self->curSkelAnime, (struct AnimationHeader*)2, 1.0f, 0.0f,
                         FUN_00240c08(self->curSkelAnime, (struct AnimationHeader*)2), 0, 5.0f);
        }
    }
}
}
