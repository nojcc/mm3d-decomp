/* armcc 5.04 b82 matched TU. */
/* FUN_00545c24 (0x545C24): turns an actor's model to its world rotation. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00545c24(Actor* actor) {
    actor->shape.rot = actor->world.rot;
}
}
