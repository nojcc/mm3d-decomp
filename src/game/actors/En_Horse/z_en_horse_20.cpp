/* armcc 5.04 b82 NON_MATCHING. */
/* EnHorse_Spawn (0x4EA2C0): puts the horse on the first free spot of rings around the player, and gives false if there
 * is none. Written from the game's code; mm goes through the points of the scene's path. offset is set whole before the
 * loop sets its z again (0x4EA2FC to 0x4EA304). */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

#ifdef NON_MATCHING
// About 80 words off.
s32 EnHorse_Spawn(EnHorse* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f prevWorldPos;
    Vec3f offset;
    Vec3f spawnPos;
    Vec3f checkPos;
    CollisionPoly* poly;
    s32 bgId;
    f32 floorY;
    Vec3f posA;
    Vec3f posB;
    Vec3f posResult;
    CollisionPoly* wallPoly;
    s32 wallBgId;
    s32 i;
    s32 j;

    prevWorldPos.x = self->actor.world.pos.x;
    prevWorldPos.y = self->actor.world.pos.y;
    prevWorldPos.z = self->actor.world.pos.z;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 200.0f;

    for (i = 0; i < 8; i++) {
        offset.z = i * 200.0f + 200.0f;
        s16 num = (i / 2) * 2 + 12;
        f32 angleStep = 256.0f / num * 256.0f;

        for (j = 0; j < num; j++) {
            if ((i == 0) && (j * 2 > 13)) {
                break;
            }

            s32 sign = (j & 1) ? -1 : 1;
            s16 step = (j + 1) / 2;
            s16 yaw = Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)) + angleStep * step * sign;

            Lib_Vec3f_TranslateAndRotateY(&player->actor.world.pos, yaw, &offset, &spawnPos);
            if ((play->sceneNum == SCENE_ROMANYMAE) && (spawnPos.x < -2800.0f)) {
                continue;
            }

            self->actor.world.pos.x = spawnPos.x;
            self->actor.world.pos.y = spawnPos.y;
            self->actor.world.pos.z = spawnPos.z;
            checkPos.x = self->actor.world.pos.x;
            checkPos.y = self->actor.world.pos.y;
            checkPos.z = self->actor.world.pos.z;
            checkPos.y += sEnHorseCsParams.unk_14;
            floorY = BgCheck_EntityRaycastFloor5(&play->colCtx, &poly, &bgId, &self->actor, &checkPos);

            if (player->actor.world.pos.y > floorY) {
                if (player->actor.world.pos.y - floorY > 63.0f) {
                    continue;
                }
            } else {
                if (floorY - player->actor.world.pos.y > 63.0f) {
                    continue;
                }
            }
            if (SurfaceType_IsHorseBlocked(&play->colCtx, poly, bgId)) {
                continue;
            }

            self->actor.world.pos.y = floorY;
            self->actor.prevPos.x = self->actor.world.pos.x;
            self->actor.prevPos.y = self->actor.world.pos.y;
            self->actor.prevPos.z = self->actor.world.pos.z;
            if (FUN_00474248(self, play)) {
                continue;
            }

            self->actor.world.rot.y = 0;
            self->actor.shape.rot.y = Actor_WorldYawTowardActor(&self->actor, &player->actor);

            Math_Vec3f_Copy(&posA, &self->actor.world.pos);
            posA.y += 40.0f;
            Math_Vec3f_Copy(&posB, &player->actor.world.pos);
            posB.y += 40.0f;
            if (BgCheck_EntityLineTest1(&play->colCtx, &posA, &posB, &posResult, &wallPoly, true, false, false, false,
                                        &wallBgId) == true) {
                continue;
            }

            FUN_0019048c(play->viewProjectionMtxF, &self->actor.world.pos, &self->actor.projectedPos,
                         &self->actor.projectedW);
            self->actor.unk_1EE = 0;
            return true;
        }
    }

    self->actor.world.pos = prevWorldPos;
    return false;
}
#endif
}
