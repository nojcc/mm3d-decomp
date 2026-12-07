/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test5/z_en_test5.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, the parameter, which is declared
 * as the EnTest5 it is rather than cast from Actor, and the (f32) casts on xLength and zLength, left to the implicit
 * conversion; EnTest5_SetupAction is static here because MM3D inlines it. */
#include "game/actors/En_Test5/z_en_test5.h"

extern "C" {

static void EnTest5_SetupAction(EnTest5* self, EnTest5ActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void EnTest5_Init(EnTest5* self, PlayState* play2) {
    PlayState* play = play2;
    WaterBox* waterBox;
    f32 ySurface;

    // If not spawned above a water source, immediately despawn
    if (!BgCheck_GetWaterSurfaceNoBgIdAlt(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z,
                                          &ySurface, &waterBox)) {
        Actor_Kill(&self->actor);
        return;
    }

    Math_Vec3s_ToVec3f(&self->minPos, &waterBox->minPos);
    self->xLength = waterBox->xLength;
    self->zLength = waterBox->zLength;

    EnTest5_SetupAction(self, EnTest5_HandleBottleAction);
}

#ifdef NON_MATCHING
// 13 words off: MM3D holds 0.0f in s0 and the coordinates in s1 for the bounds tests, and loads xzDistToPlayer and
// playerHeightRel separately where this loads them with one VLDM.
void EnTest5_HandleBottleAction(EnTest5* self, PlayState* play) {
    Player* player;
    Vec3f playerPosRelativeToWater;

    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        return;
    }

    player = GET_PLAYER(play);

    if ((player->interactRangeActor == NULL) || (player->getItemId != GI_MAX)) {
        Math_Vec3f_DistXYZAndStoreDiff(&self->minPos, &player->actor.world.pos, &playerPosRelativeToWater);

        // Make sure that the player is within the bounds of the water and deep enough to grab some
        if ((playerPosRelativeToWater.x >= 0.0f) && (playerPosRelativeToWater.x <= self->xLength) &&
            (playerPosRelativeToWater.z >= 0.0f) && (playerPosRelativeToWater.z <= self->zLength) &&
            (fabsf(playerPosRelativeToWater.y) < 100.0f) && (player->actor.depthInWater > 12.0f)) {
            Actor_OfferGetItem(&self->actor, play, GI_MAX, self->actor.xzDistToPlayer,
                               fabsf(self->actor.playerHeightRel));
        }
    }
}
#endif
}
