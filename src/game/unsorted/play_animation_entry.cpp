/* armcc 5.04 b82 matched TU. */
/* FUN_00530624 (0x530624): plays the animation an entry describes, to its last frame when it names none. Written from
 * the game's code. */
#include "global.h"

extern "C" {

void FUN_00530624(SkelAnime* skelAnime, AnimationInfo* info) {
    f32 endFrame = info->frameCount;
    if (endFrame < 0.0f) {
        endFrame = FUN_00240c0c(skelAnime, info->animation);
    }
    FUN_0046bf8c(skelAnime, info->animation, info->playSpeed, info->startFrame, endFrame, info->mode,
                 info->morphFrames);
}
}
