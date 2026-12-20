/* armcc 5.04 b82 matched TU. */
/* FUN_004f8534 (0x4F8534): the distance from the actor's world.pos to a point, as zeldaret/mm's
 * Actor_WorldDistXYZToPoint (commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c), unchanged. It keeps
 * its FUN_ name because Actor_WorldDistXYZToActor has the same bytes on another field. It sits away from the z_actor
 * code, so it has a unit of its own; the name is a placeholder. */
#include "global.h"

extern "C" {

f32 FUN_004f8534(Actor* actor, Vec3f* point) {
    return Math_Vec3f_DistXYZ(&actor->world.pos, point);
}
}
