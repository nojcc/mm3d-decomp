/* armcc 5.04 b82 matched TU. */
/* EnMaYts_ChangeAnim (0x334A14): plays one of the actor's animations. Written from the game's code. */
#include "z_en_ma_yts.h"

extern "C" {

void EnMaYts_ChangeAnim(EnMaYts* self, s32 animIndex) {
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)D_0067D0F0[animIndex].animation, 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067D0F0[animIndex].animation),
                 D_0067D0F0[animIndex].mode, D_0067D0F0[animIndex].morphFrames);
}
}
