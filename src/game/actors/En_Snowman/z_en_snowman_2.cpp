/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Snowman/z_en_snowman.c:
 * EnSnowman_SetupSplitDoNothing, which MM3D calls out of line from EnSnowman_Melt (z_en_snowman.cpp); in one unit with
 * it, armcc inlines it there. Body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * EnSnowman_SetupKill is static: MM3D inlines it, for the parent and the child. */
#include "game/actors/En_Snowman/z_en_snowman.h"

extern "C" {

static void EnSnowman_SetupKill(EnSnowman* self) {
    self->collider.base.acFlags &= ~(AC_ON | AC_HIT);
    self->collider.base.ocFlags1 &= ~(OC1_ON | OC1_HIT);
    self->actionFunc = EnSnowman_Kill;
}

void EnSnowman_SetupSplitDoNothing(EnSnowman* self) {
    self->collider.base.acFlags &= ~AC_HIT;
    self->collider.base.acFlags &= ~AC_HIT;
    self->actor.draw = NULL;
    if (self->combineState == EN_SNOWMAN_COMBINE_STATE_ACTIVE) {
        self->combineState = EN_SNOWMAN_COMBINE_STATE_NO_ABSORPTION;
    }

    self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_UPDATE_CULLING_DISABLED);
    if ((self->actor.parent != NULL) && (((EnSnowman*)self->actor.parent)->actionFunc == EnSnowman_SplitDoNothing)) {
        if ((self->actor.child != NULL) && (((EnSnowman*)self->actor.child)->actionFunc == EnSnowman_SplitDoNothing)) {
            EnSnowman_SetupKill((EnSnowman*)self->actor.parent);
            EnSnowman_SetupKill((EnSnowman*)self->actor.child);
            Actor_Kill(&self->actor);
        }
    }

    self->actionFunc = EnSnowman_SplitDoNothing;
}
}
