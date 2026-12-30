/* armcc 5.04 b82 matched TU. */
/* Two of Twinmold's functions. FUN_004ae908 (0x4AE908): starts animation 5 and makes FUN_003e8a74 the action.
 * FUN_003e8a24 (0x3E8A24): the action that stands still until the timer runs out and then does what FUN_004ae908 does,
 * which the game has inlined there (0x3E8A44 to 0x3E8A5C). Written from the game's code. */
#include "game/actors/Boss_02/z_boss_02.h"

extern "C" {

void FUN_004ae908(Boss02* self) {
    Animation_MorphToLoop(&self->skelAnime, (AnimationHeader*)5, 0.0f);
    self->actionFunc = FUN_003e8a74;
}

void FUN_003e8a24(Boss02* self, PlayState* play) {
    self->actor.speed = 0.0f;

    if (self->unk_1FE[0] == 0) {
        FUN_004ae908(self);
    }
}
}
