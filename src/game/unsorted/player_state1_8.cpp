/* armcc 5.04 b82 matched TU. */
/* FUN_001f8e18 (0x1F8E18): the player's state flag 1 0x8. Written from the game's code. */
#include "global.h"

extern "C" {

u32 FUN_001f8e18(Player* player) {
    return player->stateFlags1 & 8;
}
}
