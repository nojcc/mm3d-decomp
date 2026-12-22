/* armcc 5.04 b82 matched TU. */
/* EnMaYto_ChangeAnim (0x32D604): plays one of the actor's animations. Written from the game's code. */
#include "z_en_ma_yto.h"

extern "C" {

void EnMaYto_ChangeAnim(EnMaYto* self, s32 animIndex) {
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)D_0067CF5C[animIndex].animation, 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067CF5C[animIndex].animation),
                 D_0067CF5C[animIndex].mode, D_0067CF5C[animIndex].morphFrames);
}
}
