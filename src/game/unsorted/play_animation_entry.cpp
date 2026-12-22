/* armcc 5.04 b82 matched TU. */
/* FUN_00530624 (0x530624): plays the animation an entry describes, to its last frame when it names none. Written from
 * the game's code. */
#include "global.h"

struct Unk530624 {
    /* 0x00 */ struct AnimationHeader* animation;
    /* 0x04 */ f32 playSpeed;
    /* 0x08 */ f32 startFrame;
    /* 0x0C */ f32 endFrame;
    /* 0x10 */ s32 mode;
    /* 0x14 */ f32 morphFrames;
}; // size = 0x18

extern "C" {

void FUN_00530624(SkelAnime* skelAnime, Unk530624* info) {
    f32 endFrame = info->endFrame;
    if (endFrame < 0.0f) {
        endFrame = FUN_00240c0c(skelAnime, info->animation);
    }
    FUN_0046bf8c(skelAnime, info->animation, info->playSpeed, info->startFrame, endFrame, info->mode,
                 info->morphFrames);
}
}
