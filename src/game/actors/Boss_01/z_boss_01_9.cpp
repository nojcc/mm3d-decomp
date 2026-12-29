/* armcc 5.04 b82 matched TU. */
/* FUN_0027a8c8 (0x27A8C8): the action FUN_002fad48 sets (0x2FAE1C). When the animation ends it starts that action again
 * until unk_01FA is 5, then jumps. mm has no such function. Written from the game's code. */
#include "game/actors/Boss_01/z_boss_01.h"

extern "C" {

void FUN_0027a8c8(Boss01* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);

    if (FUN_004cfac0(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        if (self->unk_01FA >= 5) {
            Boss01_SetupJump(self, play, 3);
            self->unk_2314 = 1.0f;
            self->unk_230D = 2;
        } else {
            FUN_002fad48(self, play, 0);
        }
    }

    Boss01_SpawnDustAtFeet(self, play, 1);
}
}
