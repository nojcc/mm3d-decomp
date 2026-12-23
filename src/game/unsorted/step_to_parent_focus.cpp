/* armcc 5.04 b82 matched TU. */
/* FUN_003bb2dc (0x3BB2DC): moves the actor to its parent's focus, 5 a frame. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_003bb2dc(Actor* actor) {
    Math_Vec3f_StepTo(&actor->world.pos, &actor->parent->focus.pos, 5.0f);
}
}
