/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sob1/z_en_sob1.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the player, which is read as
 * the Actor it is rather than through GET_PLAYER's cast to Player; EnSob1_SetupAction is static here because MM3D
 * inlines it. */
#include "game/actors/En_Sob1/z_en_sob1.h"

extern "C" {

static void EnSob1_SetupAction(EnSob1* self, EnSob1ActionFunc action) {
    self->actionFunc = action;
}

void EnSob1_SetupWalk(EnSob1* self, PlayState* play) {
    Actor* player = play->actorCtx.actorLists[ACTORCAT_PLAYER].head;

    if ((player->world.pos.x >= 0.0f) && (player->world.pos.x <= 390.0f) && (player->world.pos.z >= 72.0f) &&
        (player->world.pos.z <= 365.0f)) {
        EnSob1_SetupAction(self, EnSob1_Walk);
    }
}
}
