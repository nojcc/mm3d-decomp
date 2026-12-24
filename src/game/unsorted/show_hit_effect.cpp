/* armcc 5.04 b82 matched TU. */
/* FUN_004e8f4c (0x4E8F4C): shows the hit's effect. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004e8f4c(PlayState* play, s32 flags, s32 b, Vec3f* pos, s32 scale) {
    if (scale == 0) {
        scale = 300;
    }
    if (flags & 1) {
        FUN_003f3708(play, pos, 0, b);
        EffectSsHitmark_SpawnFixedScale(play, -1, pos);
        EffectSsHitmark_SpawnFixedScale(play, -1, pos);
    } else {
        FUN_004f9374(play, -1, b, scale, pos);
    }
}
}
