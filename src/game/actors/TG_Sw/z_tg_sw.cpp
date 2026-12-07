/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_TG_Sw/z_tg_sw.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and mm's fake `if (1) {}`, which
 * it does not need. */
#include "game/actors/TG_Sw/z_tg_sw.h"

extern "C" {

void TGSw_Die(TGSw* self, PlayState* play) {
    Actor* actorIter = NULL;

    do {
        actorIter = SubS_FindActor(play, actorIter, ACTORCAT_ENEMY, ACTOR_EN_SW);
        if (actorIter == NULL) {
            break;
        }
        if (TGSW_GET_FC(&self->actor) == ENSW_GET_FC(actorIter)) {
            actorIter->parent = &self->actor;
            actorIter->speed = ABS_ALT(self->actor.world.rot.x);
            break;
        }
        actorIter = actorIter->next;
    } while (actorIter != NULL);

    actorIter = NULL;

    do {
        actorIter = SubS_FindActor(play, actorIter, ACTORCAT_NPC, ACTOR_EN_SW);

        if (actorIter == NULL) {
            break;
        }
        if (TGSW_GET_FC(&self->actor) == ENSW_GET_FC(actorIter)) {
            actorIter->parent = &self->actor;
            actorIter->speed = ABS_ALT(self->actor.world.rot.x);
            break;
        }
        actorIter = actorIter->next;
    } while (actorIter != NULL);

    Actor_Kill(&self->actor);
}
}
