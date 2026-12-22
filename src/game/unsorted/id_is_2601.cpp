/* armcc 5.04 b82 matched TU. */
/* FUN_00132ba0 (0x132BA0): whether its argument is 0x2601. Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_00132ba0(s32 id) {
    if (id == 0x2600) {
        return false;
    }
    if (id == 0x2601) {
        return true;
    }
    return false;
}
}
