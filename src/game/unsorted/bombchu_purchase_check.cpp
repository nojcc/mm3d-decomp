/* armcc 5.04 b82 matched TU. */
/* FUN_0028fd28 (0x28FD28): whether the player can buy the ammo of the slot 7: 5 without its bag, 2 when it is full, 4
 * without the rupees. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_0028fd28(PlayState* play) {
    if (GET_CUR_UPG_VALUE(1) == 0) {
        return 5;
    }
    if (Inventory_GetAmmo(7) >= CUR_CAPACITY(1)) {
        return 2;
    }
    if (gCommonData.save.rupees < play->msgCtx.firstChoicePrice) {
        return 4;
    }
    if (Item_CheckObtainability(7) == 0xFF) {
        return 0;
    }
    return 1;
}
}
