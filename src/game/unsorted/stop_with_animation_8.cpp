/* armcc 5.04 b82 matched TU. */
/* FUN_00380d54 (0x380D54): stops for a random time with its animation 8 and a sound. Written from the game's code. */
#include "global.h"
#include "unk_281c84.h"

extern "C" {

void FUN_00380d54(Unk281C84* self) {
    self->actionFunc = FUN_00281d48;
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)8, -10.0f);
    self->timer = (s16)(Rand_ZeroFloat(25.0f) + 25.0f) * 3.0f * 0.5f + 0.5f;
    Actor_PlaySfx(&self->actor, 0x10004C8);
}
}
