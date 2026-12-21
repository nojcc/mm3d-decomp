/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_actor.c: func_800BE568, kept as FUN_0048aee8, the name include/functions.h declares it by. Body
 * unchanged. */
#include "global.h"

extern "C" {

void FUN_0048aee8(Actor* actor, ColliderSphere* collider) {
    if ((collider->base.ac != NULL) && (collider->elem.acHitElem != NULL)) {
        if (collider->elem.acHitElem->atDmgInfo.dmgFlags & 0x13820) {
            actor->world.rot.y = collider->base.ac->shape.rot.y;
        } else {
            actor->world.rot.y = Actor_WorldYawTowardActor(collider->base.ac, actor);
        }
    }
}
}
