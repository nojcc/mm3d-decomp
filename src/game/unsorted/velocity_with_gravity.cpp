/* armcc 5.04 b82 matched TU. */
/* FUN_001fc0ec (0x1FC0EC): mm's Actor_UpdateVelocityWithGravity: turns the speed into a velocity and adds the gravity.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001fc0ec(Actor* actor) {
    actor->velocity.x = Math_SinS(actor->world.rot.y) * actor->speed;
    actor->velocity.z = Math_CosS(actor->world.rot.y) * actor->speed;
    actor->velocity.y += actor->gravity * (2.0f / 3.0f);
    if (actor->velocity.y < actor->terminalVelocity) {
        actor->velocity.y = actor->terminalVelocity;
    }
}
}
