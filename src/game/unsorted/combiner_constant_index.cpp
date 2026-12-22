/* armcc 5.04 b82 matched TU. */
/* FUN_00141b7c (0x141B7C): the index of a combiner constant (0x62B0 to 0x62B7), 0 when it is none of them. Written from
 * the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00141b7c(s32 name) {
    if (name == 0x62B0) {
        return 0;
    }
    if (name == 0x62B1) {
        return 1;
    }
    if (name == 0x62B2) {
        return 2;
    }
    if (name == 0x62B3) {
        return 3;
    }
    if (name == 0x62B4) {
        return 4;
    }
    if (name == 0x62B5) {
        return 5;
    }
    if (name == 0x62B6) {
        return 6;
    }
    if (name == 0x62B7) {
        return 8;
    }
    return 0;
}
}
