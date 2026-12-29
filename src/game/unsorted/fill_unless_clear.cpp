/* armcc 5.04 b82 matched TU. */
/* FUN_00190d2c (0x190D2C): hands its two numbers and a colour to FUN_001b171c unless its alpha is 0. Play_Draw and
 * TransitionFade_Draw call it. Written from the game's code; no assert string names the file. */
#include "global.h"

extern "C" {

void FUN_00190d2c(s32 arg0, s32 arg1, f32 r, f32 g, f32 b, f32 a) {
    if (a > 0.0f) {
        FUN_001b171c(arg0, arg1, r, g, b, a);
    }
}
}
