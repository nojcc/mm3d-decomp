/* armcc 5.04 b82 matched TU. */
/* FUN_005a13b8 (0x5A13B8): whether its argument is from 50 to 73. Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_005a13b8(s32 value) {
    return value >= 50 && value <= 73;
}
}
