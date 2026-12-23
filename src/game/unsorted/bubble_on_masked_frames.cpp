/* armcc 5.04 b82 matched TU. */
/* FUN_0026f724 (0x26F724): makes a bubble at the actor on the frames a mask picks. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0026f724(Actor* actor, PlayState* play, u32 mask) {
    if ((play->gameplayFrames & mask) == 0) {
        EffectSsBubble_Spawn(play, &actor->world.pos, 0.0f, 0.0f, 10.0f, 0.13f);
    }
}
}
