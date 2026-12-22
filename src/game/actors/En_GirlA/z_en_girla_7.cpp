/* armcc 5.04 b82 matched TU. */
/* FUN_00246b14 (0x246B14): CANBUY_RESULT_NEED_RUPEES when the player has fewer rupees than the price, else
 * CANBUY_RESULT_SUCCESS_1. Written from the game's code. */
#include "game/actors/En_GirlA/z_en_girla.h"

extern "C" {

s32 FUN_00246b14(PlayState* play, EnGirlA* self) {
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return CANBUY_RESULT_NEED_RUPEES;
    }
    return CANBUY_RESULT_SUCCESS_1;
}
}
