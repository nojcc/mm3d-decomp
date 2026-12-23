/* armcc 5.04 b82 matched TU. */
/* FUN_0046c9e0 (0x46C9E0): keeps its animation 1 playing, then goes back to its idle state. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/En_Ik/z_en_ik.h"

extern "C" {

void FUN_0046c9e0(EnIk* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->skelAnime.animation != (struct AnimationHeader*)1) {
            FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)1, (self->unk_E7C == 0) ? 1.0f : 1.5f, 0.0f,
                         FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)1), 3, 0.0f);
        } else {
            FUN_00376e60(self, play);
        }
    }
}
}
