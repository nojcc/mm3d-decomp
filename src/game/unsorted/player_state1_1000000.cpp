/* armcc 5.04 b82 matched TU. */
/* FUN_004c1364 (0x4C1364): sets the player's state flag 1 0x1000000. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004c1364(void* arg0, Player* player) {
    player->stateFlags1 |= 0x1000000;
}
}
