/* armcc 5.04 b82 matched TU. */
/* FUN_003f0584 (0x3F0584): whether the player stops here, starting the action for it. Written from the game's
 * code. */
#include "global.h"

extern "C" {

bool FUN_003f0584(Player* player, PlayState* play) {
    if (FUN_00236bb0(play, player)) {
        return true;
    }
    if (player->stateFlags1 & 0x02000000) {
        FUN_001f15a0(play, player, (void*)FUN_0023121c);
    } else if (FUN_0022c024(player, play)) {
        return true;
    }
    return false;
}
}
