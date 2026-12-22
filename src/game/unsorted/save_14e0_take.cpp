/* armcc 5.04 b82 matched TU. */
/* FUN_00370af0 (0x370AF0): takes its argument from the signed byte at save +0x14E0 and returns 1, or sets it to 0 and
 * returns 0 when that would go below 0. Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_00370af0(s32 amount) {
    s32 left = gCommonData.save.unk_14E0 - amount;

    if (left >= 0) {
        gCommonData.save.unk_14E0 = left;
        return true;
    }
    gCommonData.save.unk_14E0 = 0;
    return false;
}
}
