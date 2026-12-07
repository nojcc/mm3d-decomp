/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Egol/z_en_egol.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * EnEgol_Retreat has no footstep impact effects (mm's block spawning EYEGORE_EFFECT_IMPACT on the animation's
 * footstep frames is gone; only the copy of gZeroVec3f into spawnPos is left), and calls EnEgol_FootstepEffects
 * with frames 3.0f and 7.0f (mm's 5.0f and 0.0f); EnEgol_GetWaypoint is static (MM3D inlines it).
 */
#include "game/actors/En_Egol/z_en_egol.h"

extern "C" {

static void EnEgol_GetWaypoint(EnEgol* self) {
    if ((self->pathIndex != PATH_INDEX_NONE) && (self->path != NULL) &&
        !SubS_CopyPointFromPath(self->path, self->waypoint, &self->waypointPos)) {
        Actor_Kill(&self->actor);
    }
}

void EnEgol_Retreat(EnEgol* self, PlayState* play) {
    s16 angleToFacing = self->actor.world.rot.y - self->actor.yawTowardsPlayer;
    Vec3f toWaypoint;
    Vec3f spawnPos;
    Player* player = GET_PLAYER(play);

    if ((ABS_ALT(angleToFacing) < 0x3000) && (fabsf(self->actor.world.pos.y - player->actor.world.pos.y) < 50.0f) &&
        (self->actor.xzDistToPlayer < 100.0f) && (player->invincibilityTimer == 0)) {
        func_800B8D50(play, &self->actor, 2.0f, (s32)Rand_CenteredFloat(0x2000) + self->actor.world.rot.y, 5.0f, 0x10);
    }
    Math_Vec3f_Copy(&spawnPos, &gZeroVec3f);
    Math_ApproachF(&self->actor.world.pos.x, self->waypointPos.x, 0.5f,
                   fabsf(Math_SinS(self->actor.world.rot.y) * 10.0f));
    Math_ApproachF(&self->actor.world.pos.z, self->waypointPos.z, 0.5f,
                   fabsf(Math_CosS(self->actor.world.rot.y) * 10.0f));
    Math_SmoothStepToS(&self->actor.world.rot.y, Math_Vec3f_Yaw(&self->actor.world.pos, &self->waypointPos), 1, 0x7D0,
                       0);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.world.rot.y + 0x8000, 1, 0x7D0, 0);
    EnEgol_FootstepEffects(self, play, 3.0f, 7.0f);
    toWaypoint.x = self->actor.world.pos.x - self->waypointPos.x;
    toWaypoint.z = self->actor.world.pos.z - self->waypointPos.z;
    if (sqrtf(SQXZ(toWaypoint)) < 4.0f) {
        self->waypoint--;
        if (self->waypoint < 0) {
            self->waypoint = 0;
            EnEgol_SetupStop(self);
        }
        EnEgol_GetWaypoint(self);
    }
}
}
