/* armcc 5.04 b82 matched TU. */
/* Small functions around 0x608000, used by the UI screens at 0x5B6FC0, 0x5B93C0 and 0x612E00. No assert
 * string names the file, so the name is a placeholder, and each function is FUN_ until a caller or a table
 * names it. The game has a jump table in FUN_00608c54. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// About 15 words off. It matches with a case written out for each value below 8 that gives the default, which is
// steering (CONTRIBUTING section 6).
s32 FUN_00608c54(s32 arg0) {
    switch (arg0) {
        case 2:
        case 7:
            return 45;
        case 5:
            return 46;
        default:
            return 47;
    }
}
#endif

s32 FUN_00608cb4(s32 arg0) {
    switch (arg0) {
        case 1:
            return 2;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            return 1;
        default:
            return 0;
    }
}
}
