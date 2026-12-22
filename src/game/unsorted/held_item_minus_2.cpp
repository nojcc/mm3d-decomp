/* armcc 5.04 b82 matched TU. */
/* FUN_001dd088 (0x1DD088): the signed byte at +0x1FB less 2, when that is 1 to 3 and the player is not form 1 and has
 * not mask 20 on; else 0. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_001dd088(Player* player) {
    s32 value = player->heldItemAction;

    if (player->transformation == 1 || player->currentMask == 20) {
        return 0;
    }
    value -= 2;
    if (value < 1) {
        return 0;
    }
    if (value > 3) {
        return 0;
    }
    return value;
}
}
