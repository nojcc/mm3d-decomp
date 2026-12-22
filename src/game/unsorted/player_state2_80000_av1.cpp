/* armcc 5.04 b82 matched TU. */
/* FUN_004939d8 (0x4939D8): whether the player has state flag 2 0x80000 and the signed byte at +0x11E4C is 1 or 3.
 * Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_004939d8(PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((player->stateFlags2 & 0x80000) && (player->av1.actionVar1 == 1 || player->av1.actionVar1 == 3)) {
        return true;
    }
    return false;
}
}
