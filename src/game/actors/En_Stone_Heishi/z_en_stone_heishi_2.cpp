/* armcc 5.04 b82 matched TU. */
/* EnStoneheishi_ChangeAnim (0x2F73C4): plays one of the actor's animations, the sixth from frame 55. Written from the
 * game's code. */
#include "z_en_stone_heishi.h"

extern "C" {

void EnStoneheishi_ChangeAnim(EnStoneheishi* self, s32 animIndex) {
    f32 startFrame = 0.0f;
    self->animIndex = animIndex;
    self->animEndFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_00625180[animIndex]);
    if (animIndex == 5) {
        startFrame = 55.0f;
    }
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)D_00625180[self->animIndex], D_0062518C[self->animIndex],
                 startFrame, self->animEndFrame, D_00683DB0[self->animIndex], D_00683DBC[self->animIndex]);
    self->skelAnime.unk_89 = D_006251BC[self->animIndex];
}
}
