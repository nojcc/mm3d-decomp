/* armcc 5.04 b82 matched TU. */
/* FUN_004ae908 (0x4AE908): starts the animation 5 and sets the function at +0x5E24 to FUN_003e8a74. Written from the
 * game's code. */
#include "game/actors/Boss_02/z_boss_02.h"

extern "C" {

void FUN_004ae908(Boss02* self) {
    Animation_MorphToLoop(&self->skelAnime, (AnimationHeader*)5, 0.0f);
    self->actionFunc = FUN_003e8a74;
}
}
