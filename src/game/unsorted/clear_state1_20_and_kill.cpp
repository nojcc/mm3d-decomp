/* armcc 5.04 b82 matched TU. */
/* FUN_002ed274 (0x2ED274): clears the player's state flag 1 0x20 and kills the actor. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_002ed274(Actor* self, PlayState* play) {
    GET_PLAYER(play)->stateFlags1 &= ~0x20;
    Actor_Kill(self);
}
}
