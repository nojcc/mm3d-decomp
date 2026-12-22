/* armcc 5.04 b82 matched TU. */
/* FUN_00241ccc (0x241CCC): what stops a shot: 6 without a quiver, 7 with a full one, 4 when the rupees do not cover
 * the price, 1 when nothing does. FUN_00545fa0 (0x545FA0): what stops a purchase of arrows: 5 without a quiver, 2
 * with a full one, 4 when the rupees do not cover the price, 1 when nothing does. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_00241ccc(PlayState* play) {
    if (GET_CUR_UPG_VALUE(0) == 0) {
        return 6;
    }
    if (Inventory_GetAmmo(1) >= CUR_CAPACITY(0)) {
        return 7;
    }
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return 4;
    }
    return 1;
}

s32 FUN_00545fa0(PlayState* play) {
    if (GET_CUR_UPG_VALUE(1) == 0) {
        return 5;
    }
    if (Inventory_GetAmmo(6) >= CUR_CAPACITY(1)) {
        return 2;
    }
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return 4;
    }
    return 1;
}
}
