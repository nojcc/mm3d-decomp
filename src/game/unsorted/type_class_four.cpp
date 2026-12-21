/* armcc 5.04 b82 matched TU. */
/* FUN_00167a84 (0x167A84): folds a type into four classes: 0 and 1 stay, 6 and 7 give 2, anything else 3 (callers
 * 0x1565E4, 0x5ECAB0, 0x5ECB30). Written from the game's code: no zeldaret counterpart. No assert string names the
 * file, so the name is a placeholder. */
#include "global.h"

extern "C" s32 FUN_00167a84(s32 type) {
    switch (type) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 6:
        case 7:
            return 2;
        default:
            return 3;
    }
}
