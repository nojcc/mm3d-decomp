/* armcc 5.04 b82 matched TU. */
/* FUN_002c315c (0x2C315C): has the actor float where it is for a while. Written from the game's code. */
#include "unk_2c315c.h"

extern "C" {

void FUN_002c315c(Unk2C315C* self) {
    if (self->actionFunc != FUN_0024f320) {
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)4, -3.0f);
    }
    self->unk_28E = FUN_001f7488(15, 3);
    self->unk_28D |= 7;
    self->actionFunc = FUN_0053c7f8;
}
}
