/* armcc 5.04 b82 matched TU. */
/* FUN_002f4990 (0x2F4990): whether any byte of the eight pairs at 0x79BBB9 is set. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_002f4990(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_0079BBB9[i][0] != 0 || D_0079BBB9[i][1] != 0) {
            return true;
        }
    }
    return false;
}
}
