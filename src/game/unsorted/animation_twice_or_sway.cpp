/* armcc 5.04 b82 matched TU. */
/* FUN_00411e94 (0x411E94): repeats the actor's animation while its timer runs, then plays the third and starts to sway.
 * Written from the game's code. */
#include "global.h"
#include "unk_37837c.h"

extern "C" {

void FUN_00411e94(Unk37837C* self, PlayState* play) {
    if (SkelAnime_Update(self->skelAnime)) {
        if (self->timer > 0) {
            self->timer--;
            FUN_0046bf8c(self->skelAnime, self->skelAnime->unk_3C.animation, 1.0f, 0.0f,
                         FUN_00240c08(self->skelAnime, self->skelAnime->unk_3C.animation), 2, 0.0f);
        } else {
            self->timer = 240;
            self->actionFunc = FUN_0037837c;
            FUN_0046bf8c(self->skelAnime, (struct AnimationHeader*)2, 1.0f, 0.0f,
                         FUN_00240c08(self->skelAnime, (struct AnimationHeader*)2), 0, 5.0f);
        }
    }
}
}
