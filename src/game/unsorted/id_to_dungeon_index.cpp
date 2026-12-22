/* armcc 5.04 b82 matched TU. */
/* FUN_00167aa4 (0x167AA4): 1 for 5, 2 for 6, 3 for 4 and 0x6010, else 0. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00167aa4(s32 id) {
    if (id == 5) {
        return 1;
    }
    if (id == 6) {
        return 2;
    }
    if (id == 0x6010 || id == 4) {
        return 3;
    }
    return 0;
}
}
