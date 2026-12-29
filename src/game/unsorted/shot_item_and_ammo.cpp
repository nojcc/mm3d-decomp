/* armcc 5.04 b82 matched TU. */
/* FUN_0022f5bc (0x22F5BC): finds the item and the arrow the player shoots, and how many are left. Written from the
 * game's code. */
#include "global.h"

extern "C" {

s32 FUN_0022f5bc(PlayState* play, Player* player, s32* itemId, s32* typeParam) {
    if (player->heldItemAction == 18) {
        *itemId = 9;
        *typeParam = (player->transformation == PLAYER_FORM_DEKU) ? 7 : 6;
    } else {
        *itemId = 1;
        if (player->stateFlags1 & 0x800000) {
            *typeParam = 1;
        } else {
            *typeParam = player->heldItemAction - 7;
        }
    }
    if (player->transformation == PLAYER_FORM_DEKU) {
        return (gCommonData.save.magic >= 2 || (CHECK_WEEKEVENTREG(WEEKEVENTREG_08_01) && play->sceneNum == 17)) ? 1
                                                                                                                 : 0;
    }
    if (player->stateFlags3 & 0x400) {
        return 1;
    }
    if (gCommonData.minigameStatus == 1) {
        return play->interfaceCtx.minigameAmmo;
    }
    if (play->bButtonAmmoPlusOne != 0) {
        return play->bButtonAmmoPlusOne;
    }
    return Inventory_GetAmmo(*itemId);
}
}
