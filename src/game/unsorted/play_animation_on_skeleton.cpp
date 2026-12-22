/* armcc 5.04 b82 matched TU. */
/* FUN_004b9d20 (0x4B9D20): plays an animation once on a skeleton that it makes the actor's own. Written from the game's
 * code. */
#include "global.h"

struct Unk4B9D20 {
    /* 0x0000 */ char unk_0000[0x13E0];
    /* 0x13E0 */ SkelAnime* skelAnime;
    /* 0x13E4 */ char unk_13E4[0x3C];
    /* 0x1420 */ s32 unk_1420;
    /* 0x1424 */ s32 unk_1424;
}; // size = 0x1428

extern "C" {

void FUN_004b9d20(Unk4B9D20* self, s32 arg1, s32 arg2, SkelAnime* skelAnime, struct AnimationHeader* animation,
                  f32 morphFrames) {
    self->skelAnime = skelAnime;
    FUN_0046bf8c(self->skelAnime, animation, 1.0f, 0.0f, FUN_00240c08(self->skelAnime, animation), 2, morphFrames);
    self->unk_1420 = arg1;
    self->unk_1424 = arg2;
}
}
