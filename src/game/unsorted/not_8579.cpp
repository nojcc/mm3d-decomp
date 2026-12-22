/* armcc 5.04 b82 matched TU. */
/* FUN_00157b08 (0x157B08): whether its argument is not 0x8579. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00157b08(s32 id) {
    if (id == 0x8579) {
        return false;
    }
    return true;
}
}
