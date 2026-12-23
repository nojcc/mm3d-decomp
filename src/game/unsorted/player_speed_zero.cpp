/* armcc 5.04 b82 matched TU. */
/* FUN_003e09c8 (0x3E09C8): stops the player: clears speedXZ and the actor's speed. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_003e09c8(void* arg0, Player* player) {
    player->speedXZ = 0.0f;
    player->actor.speed = 0.0f;
}
}
