/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_actor.c.
 * func_800BE504 in its own unit. MM3D returns without turning when the AC actor or the hitting element is null.
 * The damage mask is mm's: normal, fire, ice and light arrows, and the deku bubble. */
#include "global.h"

extern "C" {

void func_800BE504(Actor* actor, ColliderCylinder* cyl) {
    if ((cyl->base.ac != NULL) && (cyl->elem.acHitElem != NULL)) {
        if (cyl->elem.acHitElem->atDmgInfo.dmgFlags & (0x10000 | 0x2000 | 0x1000 | 0x800 | 0x20)) {
            actor->world.rot.y = cyl->base.ac->shape.rot.y;
        } else {
            actor->world.rot.y = Actor_WorldYawTowardActor(cyl->base.ac, actor);
        }
    }
}
}
