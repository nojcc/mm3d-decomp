/* armcc 5.04 b82 matched TU. */
/* FUN_00380d54 (0x380D54): stops for a random time with its animation 8 and a sound. Written from the game's code. */
#include "global.h"
#include "game/actors/Boss_05/z_boss_05.h"

extern "C" {

void FUN_00380d54(Boss05* self, PlayState* play) {
    self->actionFunc = FUN_00281d48;
    Animation_MorphToLoop(&self->skelAnime, 8, -10.0f);
    self->timers[0] = (s16)(Rand_ZeroFloat(25.0f) + 25.0f) * 3.0f * 0.5f + 0.5f;
    Actor_PlaySfx(&self->dyna.actor, 0x10004C8);
}
}
