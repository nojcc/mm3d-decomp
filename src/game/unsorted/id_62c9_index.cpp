/* armcc 5.04 b82 matched TU. */
/* FUN_00141b48 (0x141B48): 1 for 0x62C9, 2 for 0x62CA, else 0. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00141b48(s32 id) {
    if (id == 0x62C8) {
        return 0;
    }
    if (id == 0x62C9) {
        return 1;
    }
    if (id == 0x62CA) {
        return 2;
    }
    return 0;
}
}
