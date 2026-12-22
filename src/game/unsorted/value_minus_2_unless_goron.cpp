/* armcc 5.04 b82 matched TU. */
/* FUN_001dddf8 (0x1DDDF8): its second argument minus 2 when that is from 1 to 3, else 0; 0 also for the Goron form or
 * mask 20. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_001dddf8(Player* player, s32 value) {
    if (player->transformation == PLAYER_FORM_GORON || player->currentMask == 20) {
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
