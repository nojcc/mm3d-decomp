/* armcc 5.04 b82 matched TU. */
/* EnMa4_ChangeAnim (0x2A2E50): plays one of the actor's animations. Written from the game's code. */
#include "z_en_ma4.h"

extern "C" {

void EnMa4_ChangeAnim(EnMa4* self, s32 animIndex) {
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)D_0067C8DC[animIndex].animation, 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067C8DC[animIndex].animation),
                 D_0067C8DC[animIndex].mode, D_0067C8DC[animIndex].morphFrames);
}
}
