/* armcc 5.04 b82. FUN_001e6b44 is NON_MATCHING: see the comment on it. */
/* FUN_001e6b44 (0x1E6B44): maps a value from 21 to 43 to 0 to 22 and anything else to -1; its first argument is not
 * read (callers 0x1DEEEC, 0x1E2E88 and 0x1FF31C). Written from the game's code: no zeldaret counterpart. No assert
 * string names the file, so the name is a placeholder. */
#include "global.h"

#ifdef NON_MATCHING
// About 4 words off. It matches with the two bounds tested in nested ifs, which is steering (CONTRIBUTING section 6).
extern "C" s32 FUN_001e6b44(void* self, s32 item) {
    s32 index = item - 21;

    if (index >= 0 && index <= 22) {
        return index;
    }
    return -1;
}
#endif
