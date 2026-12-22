/* armcc 5.04 b82 matched TU. */
/* FUN_003500d0 (0x3500D0): CANBUY_RESULT_NEED_RUPEES (4) when the player has fewer rupees than the price, else 0, as
 * FUN_00246b14 does for EnGirlA. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_003500d0(PlayState* play) {
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return 4;
    }
    return 0;
}
}
