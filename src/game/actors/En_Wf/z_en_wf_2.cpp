/* armcc 5.04 b82 matched TU. */
/* FUN_002f9fd4 (0x2F9FD4): shrinks the wolfos and gathers speed for its timer, then hides it. FUN_0030b5d0
 * (0x30B5D0): has the wolfos stand for a random time, narrowed to 16 bits before it is scaled, as the game does.
 * Written from the game's code. */
#include "z_en_wf.h"

extern "C" {

void FUN_002f9fd4(EnWf* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->unk_2A0 > 0) {
            self->actor.scale.y -= self->actor.scale.x * 0.125f;
            Math_StepToF(&self->actor.shape.shadowScale, 0.0f, 8.75f);
            self->unk_2A0--;
        } else {
            self->collider2.base.acFlags &= ~1;
            self->actor.shape.shadowScale = 0.0f;
            self->actor.scale.y = 0.0f;
            self->actor.flags &= ~1;
            self->unk_2A0 = 90;
            self->actionFunc = FUN_003796bc;
        }
    }
}

void FUN_0030b5d0(EnWf* self) {
    self->collider2.base.acFlags |= 1;
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)0, -4.0f);
    self->unk_2A0 = (s16)((s32)Rand_ZeroFloat(10.0f) + 2) * 3.0f * 0.5f + 0.5f;
    self->actor.speed = 0.0f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->actionFunc = func_80991280;
}
}
