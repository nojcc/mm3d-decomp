/* armcc 5.04 b82 matched TU. */
/* FUN_001987c4 (0x1987C4): the bytes in N rows of its second argument's 3-byte pixels, each row padded to 4 bytes.
 * Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_001987c4(void* arg0, s32 width, s32 height) {
    s32 pad = (4 - width * 3) & 3;

    return width * height * 3 + pad * height;
}
}
