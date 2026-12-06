/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wallmas/z_en_wallmas.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the player, which is read as
 * the Actor it is rather than through GET_PLAYER's cast to Player. */
#include "game/actors/En_Wallmas/z_en_wallmas.h"

extern "C" {

void EnWallmas_WaitForProximity(EnWallmas* self, PlayState* play) {
    Actor* player = play->actorCtx.actorLists[ACTORCAT_PLAYER].head;

    if (Math_Vec3f_DistXZ(&self->actor.home.pos, &player->world.pos) < self->detectionRadius) {
        EnWallmas_TimerInit(self, play);
    }
}
}
