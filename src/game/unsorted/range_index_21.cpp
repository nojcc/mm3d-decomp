/* armcc 5.04 b82 matched TU. */
/* FUN_001e6b44 (0x1E6B44): maps a value from 21 to 43 to 0 to 22 and anything else to -1; its first argument is not
 * read (callers 0x1DEEEC, 0x1E2E88 and 0x1FF31C). The two bounds are tested in nested ifs: one combined test folds into
 * an unsigned compare, which the game does not do. Written from the game's code: no zeldaret counterpart. No assert
 * string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" s32 FUN_001e6b44(void* self, s32 item) {
    s32 index = item - 21;

    if (index >= 0) {
        if (index <= 22) {
            return index;
        }
    }
    return -1;
}
