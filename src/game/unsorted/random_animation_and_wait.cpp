/* armcc 5.04 b82 matched TU. */
/* FUN_003794b0 (0x3794B0): plays one of three animations at random and waits for a random time. Written from the game's
 * code. */
#include "game/actors/Boss_07/z_boss_07.h"

extern "C" {

void FUN_003794b0(Boss07* self, PlayState* play) {
    self->actionFunc = FUN_0026fa2c;
    self->animIndex = Rand_ZeroFloat(2.999f);
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)D_006600A2[self->animIndex], -10.0f);
    self->actor.flags |= 1;
    self->timers[0] = (Rand_ZeroFloat(50.0f) + 50.0f) * 3.0f * 0.5f + 0.5f;
}
}
