/* armcc 5.04 b82 matched TU. */
/* FUN_00231fb8 (0x231FB8): calls FUN_00231fc8 on the player with 4. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00231fb8(PlayState* play) {
    FUN_00231fc8(GET_PLAYER(play), 4);
}
}
