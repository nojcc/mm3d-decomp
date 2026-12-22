/* armcc 5.04 b82 matched TU. */
/* Collider_UpdateSpheresElement (0x514D78): moves one sphere of a collider to the actor, at its scale. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void Collider_UpdateSpheresElement(ColliderJntSph* jntSph, s32 index, Actor* actor) {
    if (index >= jntSph->count) {
        return;
    }
    jntSph->elements[index].dim.worldSphere.center.x =
        jntSph->elements[index].dim.modelSphere.center.x + actor->world.pos.x;
    jntSph->elements[index].dim.worldSphere.center.y =
        jntSph->elements[index].dim.modelSphere.center.y + actor->world.pos.y;
    jntSph->elements[index].dim.worldSphere.center.z =
        jntSph->elements[index].dim.modelSphere.center.z + actor->world.pos.z;
    jntSph->elements[index].dim.worldSphere.radius =
        jntSph->elements[index].dim.modelSphere.radius * jntSph->elements[index].dim.scale;
}
}
