/* armcc 5.04 b82 matched TU. */
/* FUN_001951b8 (0x1951B8): a value from -2 to 2 as the graphics chip's 13-bit fixed-point number. Written from the
 * game's code. */
#include "global.h"

static inline u32 Bits(f32 v) {
    return *(u32*)&v;
}

extern "C" {

u32 FUN_001951b8(f32 value) {
    u32 bits = Bits(value);

    if (value == 0.0f || (bits << 1 >> 24) == 255) {
        return 0;
    }
    value = (value + 2.0f) * 2048.0f;
    if (value < 0.0f) {
        value = 0.0f;
    } else if (value >= 8192.0f) {
        value = 8191.0f;
    }
    if (value >= 4096.0f) {
        return value - 4096.0f;
    }
    return value + 4096.0f;
}
}
