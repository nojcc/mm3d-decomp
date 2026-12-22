/* armcc 5.04 b82 matched TU. */
/* FUN_001331f8 (0x1331F8): turns a color of floats into one of bytes, each held between 0 and 255. Written from the
 * game's code. */
#include "global.h"

static inline u8 ToByte(f32 v) {
    s32 value = v * 255.0f;
    if (value < 0) {
        value = 0;
    } else {
        if (value > 255) {
            value = 255;
        }
        value = (u8)value;
    }
    return value;
}

extern "C" {

void FUN_001331f8(u8* dest, const f32* color) {
    dest[0] = ToByte(color[0]);
    dest[1] = ToByte(color[1]);
    dest[2] = ToByte(color[2]);
    dest[3] = ToByte(color[3]);
}
}
