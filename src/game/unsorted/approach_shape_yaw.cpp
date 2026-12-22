/* armcc 5.04 b82 matched TU. */
/* FUN_0052b9f0 (0x52B9F0): turns the shape's yaw towards the world yaw, by a third at most 0x2AA8 a step. Written from
 * the game's code. */
#include "global.h"

extern "C" {

void FUN_0052b9f0(Actor* self) {
    Math_ApproachS(&self->shape.rot.y, self->world.rot.y, 3, 0x2AA8);
}
}
