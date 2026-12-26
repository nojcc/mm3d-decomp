/* armcc 5.04 b82 matched TU. */
/* FUN_0055b618 (0x55B618): stops and swings, then waits. Written from the game's code. */
#include "global.h"
#include "game/actors/Boss_01/z_boss_01.h"

extern "C" {

void FUN_0055b618(Boss01* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_ApproachZeroF(&self->actor.speed, 1.0f, 1.0f);
    if (FUN_0022dc60(&self->skelAnime, 3.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, 0x10009A7);
    }
    if (FUN_004cfac0(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        Boss01_SetupWait(self, play, 100);
    }
    self->unk_0210 = 2;
    if (self->skelAnime.unk_3C.curFrame >= 3.0f) {
        if (self->skelAnime.unk_3C.curFrame <= 8.0f) {
            self->unk_359 = 1;
        }
    }
}
}
