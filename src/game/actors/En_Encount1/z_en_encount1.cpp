/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Encount1/z_en_encount1.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the active-count
 * comparisons, which MM3D writes with the maximum first. sActorIds and sActorParams
 * are extern: this file does not define the rest of the actor's data. */
#include "game/actors/En_Encount1/z_en_encount1.h"

extern "C" {

extern s16 sEnEncount1ActorIds[];    // mm's sActorIds
extern s16 sEnEncount1ActorParams[]; // mm's sActorParams

void EnEncount1_SpawnActor(EnEncount1* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f spawnPos;
    f32 scale;
    f32 floorHeight;
    s16 rotY;
    s16 actorId;
    s32 actorParams;
    CollisionPoly* floorPoly;
    s32 bgId;

    if (((self->spawnActiveMax <= self->spawnActiveCount) ||
         ((self->spawnDistanceMax > 0.0f) && (self->spawnDistanceMax < self->actor.xzDistToPlayer)) ||
         ((self->spawnTotalMax > 0) && (self->spawnTotalMax <= self->spawnTotalCount)))) {
        return;
    }

    if (self->timer != 0) {
        self->timer++;
        if (self->timer < self->spawnTimeMin) {
            return;
        }
    }

    self->timer = 0;
    switch (self->type) {
        case EN_ENCOUNT1_GRASSHOPPER:
            scale = Rand_CenteredFloat(40.0f) + 200.0f;
            rotY = player->actor.shape.rot.y;
            if (self->spawnActiveCount & 1) {
                rotY = -rotY;
                scale = Rand_CenteredFloat(20.0f) + 100.0f;
            }
            spawnPos.x = player->actor.world.pos.x + (Math_SinS(rotY) * scale) + Rand_CenteredFloat(40.0f);
            spawnPos.y = player->actor.floorHeight + 120.0f;
            spawnPos.z = player->actor.world.pos.z + (Math_CosS(rotY) * scale) + Rand_CenteredFloat(40.0f);
            floorHeight = BgCheck_EntityRaycastFloor5(&play->colCtx, &floorPoly, &bgId, &self->actor, &spawnPos);
            if ((floorHeight <= BGCHECK_Y_MIN) ||
                ((player->actor.depthInWater != BGCHECK_Y_MIN) &&
                 (floorHeight < (player->actor.world.pos.y - player->actor.depthInWater)))) {
                return;
            }
            spawnPos.y = floorHeight;
            break;

        case EN_ENCOUNT1_WALLMASTER:
            Math_Vec3f_Copy(&spawnPos, &player->actor.world.pos);
            break;

        case EN_ENCOUNT1_SKULLFISH_RESPAWNING:
            scale = Rand_CenteredFloat(250.0f) + 500.0f;
            rotY = player->actor.shape.rot.y;
            spawnPos.x = player->actor.world.pos.x + (Math_SinS(rotY) * scale) + Rand_CenteredFloat(40.0f);
            spawnPos.y = player->actor.world.pos.y - Rand_ZeroFloat(20.0f);
            spawnPos.z = player->actor.world.pos.z + (Math_CosS(rotY) * scale) + Rand_CenteredFloat(40.0f);
            floorHeight = BgCheck_EntityRaycastFloor5(&play->colCtx, &floorPoly, &bgId, &self->actor, &spawnPos);
            if (!(player->stateFlags1 & PLAYER_STATE1_8000000) || (floorHeight <= BGCHECK_Y_MIN) ||
                (player->actor.depthInWater < floorHeight)) {
                return;
            }
            break;

        case EN_ENCOUNT1_SKULLFISH_PATHING:
            if ((self->path != NULL) && !SubS_CopyPointFromPath(self->path, 0, &spawnPos)) {
                Actor_Kill(&self->actor);
            }
            break;

        default:
            break;
    }

    actorId = sEnEncount1ActorIds[self->type];
    actorParams = sEnEncount1ActorParams[self->type];
    if (Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, actorId, spawnPos.x, spawnPos.y, spawnPos.z, 0, 0, 0,
                           actorParams) != NULL) {
        self->spawnActiveCount++;
        if (self->spawnTotalMax > 0) {
            self->spawnTotalCount++;
        }

        if ((self->spawnActiveMax <= self->spawnActiveCount) && (self->spawnTimeMin != 0)) {
            self->timer = 1;
        }
    }
}
}
