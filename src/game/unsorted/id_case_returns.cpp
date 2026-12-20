/* armcc 5.04 b82 matched TU. */
/* FUN_00125a28 (0x125A28): maps four ids to an index. Written from the game's code: no zeldaret counterpart. No assert
 * string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

s32 FUN_00125a28(s32 id) {
    if (id == 0x8058 || id == 0x6050) {
        return 0;
    }
    if (id == 0x8057) {
        return 2;
    }
    if (id == 0x8D62) {
        return 3;
    }
    if (id == 0x8056) {
        return 4;
    }
    return 0;
}
}
