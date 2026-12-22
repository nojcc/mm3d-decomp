/* armcc 5.04 b82 matched TU. */
/* FUN_00157c2c (0x157C2C): the id of a scale: 1, 2, 4, 8, 1/4 or 1/2. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00157c2c(f32 scale) {
    if (scale == 1.0f) {
        return 0;
    }
    if (scale == 2.0f) {
        return 1;
    }
    if (scale == 4.0f) {
        return 2;
    }
    if (scale == 8.0f) {
        return 3;
    }
    if (scale == 0.25f) {
        return 6;
    }
    if (scale == 0.5f) {
        return 7;
    }
    return 0;
}
}
