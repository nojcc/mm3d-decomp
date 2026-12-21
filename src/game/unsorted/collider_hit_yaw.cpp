/* armcc 5.04 b82 matched TU. */
/* FUN_004cfa54 (0x4CFA54): turns an actor toward what hit one element of its ColliderJntSph. For an arrow or a Deku
 * bubble (dmgFlags 0x13820, as mm's ObjMine tests) world.rot.y takes the attacker's shape.rot.y, otherwise the
 * attacker's yaw toward the actor. Called by five actors, EnPametfrog_ApplyDamageEffect among them. Written from the
 * game's code: no zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

void FUN_004cfa54(Actor* actor, ColliderJntSph* collider, s32 index) {
    Actor* ac = collider->base.ac;
    ColliderElement* acHitElem;

    if (ac != NULL) {
        acHitElem = collider->elements[index].base.acHitElem;
        if (acHitElem != NULL) {
            if (acHitElem->atDmgInfo.dmgFlags & 0x13820) {
                actor->world.rot.y = ac->shape.rot.y;
            } else {
                actor->world.rot.y = Actor_WorldYawTowardActor(ac, actor);
            }
        }
    }
}
}
