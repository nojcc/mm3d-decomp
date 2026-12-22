/* armcc 5.04 b82 matched TU. */
/* FUN_0059c0b0 (0x59C0B0): calls FUN_0059c0c0 on the player with 4. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0059c0b0(PlayState* play) {
    FUN_0059c0c0(GET_PLAYER(play), 4);
}
}
