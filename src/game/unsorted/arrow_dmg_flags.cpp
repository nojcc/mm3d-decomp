/* armcc 5.04 b82 matched TU. */
/* FUN_00472df8 (0x472DF8): sArrowDmgFlags[N], or 0 for N of 9 or more. Written from the game's code. */
#include "global.h"

extern "C" {

extern u32 sArrowDmgFlags[9]; // 0x006576E0

u32 FUN_00472df8(u32 index) {
    if (index >= 9) {
        return 0;
    }
    return sArrowDmgFlags[index];
}
}
