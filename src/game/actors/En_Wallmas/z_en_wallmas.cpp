/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wallmas/z_en_wallmas.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the player, which is read as
 * the Actor it is rather than through GET_PLAYER's cast to Player.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Wallmas/z_en_wallmas.h"

extern "C" {

void EnWallmas_WaitForProximity(EnWallmas* self, PlayState* play) {
    Actor* player = play->actorCtx.actorLists[ACTORCAT_PLAYER].head;

    if (Math_Vec3f_DistXZ(&self->actor.home.pos, &player->world.pos) < self->detectionRadius) {
        EnWallmas_TimerInit(self, play);
    }
}

void EnWallmas_Die(EnWallmas* self, PlayState* play) {
    if (Math_StepToF(&self->actor.scale.x, 0.0f, 0.0015f)) {
        Actor_SetScale(&self->actor, 0.01f);
        Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x90);
        Actor_Kill(&self->actor);
    }

    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    CopyF32(&self->actor.scale.y, &self->actor.scale.x);
}
}
