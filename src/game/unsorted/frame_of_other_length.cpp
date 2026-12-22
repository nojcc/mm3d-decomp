/* armcc 5.04 b82 matched TU. */
/* FUN_00236814 (0x236814): a frame of an animation made from a frame of another length, wrapped into the animation.
 * Written from the game's code. */
#include "global.h"

extern "C" {

f32 FUN_00236814(SkelAnime* skelAnime, struct AnimationHeader* animation, f32 frame, f32 length) {
    f32 count = FUN_00224424(skelAnime, animation) + 1.0f;
    f32 result = count / length * frame;

    if (result < -1.0f) {
        result += count;
    } else if (result >= count - 1.0f) {
        result -= count;
    }
    return result;
}
}
