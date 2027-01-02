/* armcc 5.04 b82 matched TU. */
/* FUN_00281c84 (0x281C84): slows to a stop, and when its timer is out starts its next animation, with a sound, for a
 * time of its own. Written from the game's code. */
#include "global.h"
#include "game/actors/Boss_05/z_boss_05.h"

extern "C" {

void FUN_00281c84(Boss05* self, PlayState* play) {
    Math_ApproachZeroF(&self->dyna.actor.speed, 1.0f, 2.5f);
    if (self->timers[0] == 0) {
        self->actionFunc = FUN_00281d48;
        Animation_MorphToLoop(&self->skelAnime, 8, -10.0f);
        self->timers[0] = (s16)(Rand_ZeroFloat(25.0f) + 25.0f) * 3.0f * 0.5f + 0.5f;
        Actor_PlaySfx(&self->dyna.actor, 0x10004C8);
    }
}
}
