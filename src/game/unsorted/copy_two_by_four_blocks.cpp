/* armcc 5.04 b82 matched TU. */
/* FUN_005d0548 (0x5D0548): copies four blocks of two by four words. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_005d0548(u32* dst, u32* src, s32 width, s32* offsets) {
    s32 i;

    for (i = 4; i > 0; i--) {
        u32* p = &src[offsets[i]];

        *dst++ = p[0];
        *dst++ = p[width];
        *dst++ = p[1];
        *dst++ = p[width + 1];
        p += width * 2;
        *dst++ = p[0];
        *dst++ = p[width];
        *dst++ = p[1];
        *dst++ = p[width + 1];
    }
}
}
