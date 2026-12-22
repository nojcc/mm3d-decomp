/* armcc 5.04 b82 matched TU. */
/* FUN_00195168 (0x195168): a value from 0 to 1 as an 11-bit fraction. Written from the game's code. */
#include "global.h"

static inline u32 Bits(f32 v) {
    return *(u32*)&v;
}

extern "C" {

u32 FUN_00195168(f32 value) {
    u32 bits = Bits(value);
    u32 result = 0;

    if (value <= 0.0f || (bits << 1 >> 24) == 255) {
        return result;
    }
    value *= 2048.0f;
    if (value < 2048.0f) {
        result = value;
    } else {
        result = 0x7FF;
    }
    return result;
}
}
