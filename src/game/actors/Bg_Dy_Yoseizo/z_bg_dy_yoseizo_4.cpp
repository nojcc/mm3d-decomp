/* armcc 5.04 b82 matched TU. */
/* FUN_003e3648 (0x3E3648): plays one of the Great Fairy's animations with two sounds and stops it. Written from the
 * game's code. */
#include "z_bg_dy_yoseizo.h"

extern "C" {

void FUN_003e3648(BgDyYoseizo* self, s32 animIndex) {
    FUN_0046bf8c(&self->skelAnime, sBgDyYoseizoAnimations[animIndex], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sBgDyYoseizoAnimations[animIndex]), 0, 0.0f);
    self->actionFunc = func_80A0AE1C;
    Actor_PlaySfx(&self->actor, 0x1000851);
    Actor_PlaySfx(&self->actor, 0x10002D6);
    self->actor.velocity.y = 0.0f;
    self->unk2F0 = 0.0f;
    self->unk2F4 = 0.0f;
    self->unk2F8 = 0;
    self->actor.shape.yOffset = 0.0f;
}
}
