/* armcc 5.04 b82 matched TU. */
/* Play_SetupRespawnPoint (0x226C98): mm's Play_SetupRespawnPoint: records the player's position, the entrance and the
 * room's flags to respawn at, except in the scene 7. Play_SetRespawnData is inlined. CopyF32 copies a float where the
 * game copies it through a core register. Written from the game's code. */
#include "global.h"

static inline void Vec3f_CopyWords(Vec3f* dst, const Vec3f* src) {
    CopyF32(&dst->x, &src->x);
    CopyF32(&dst->y, &src->y);
    CopyF32(&dst->z, &src->z);
}

static inline void Play_SetRespawnDataInline(PlayState* play, s32 respawnMode, u16 entrance, s32 roomIndex,
                                             s32 playerParams, Vec3f* pos, s16 yaw) {
    gCommonData.respawn[respawnMode].entrance = FUN_00233274(entrance >> 9, 0, entrance & 0xF);
    gCommonData.respawn[respawnMode].room = roomIndex;
    Vec3f_CopyWords((Vec3f*)gCommonData.respawn[respawnMode].pos, pos);
    gCommonData.respawn[respawnMode].yaw = yaw;
    gCommonData.respawn[respawnMode].playerParams = playerParams;
    gCommonData.respawn[respawnMode].tempSwitchFlags = play->actorCtx.sceneFlags.switches[2];
    gCommonData.respawn[respawnMode].unk_18 = play->actorCtx.sceneFlags.collectible[1];
    gCommonData.respawn[respawnMode].tempCollectFlags = play->actorCtx.sceneFlags.collectible[2];
}

extern "C" {

void Play_SetupRespawnPoint(PlayState* play, s32 respawnMode, s32 playerParams) {
    Player* player = GET_PLAYER(play);

    if (play->sceneNum != 7) {
        Play_SetRespawnDataInline(play, respawnMode, gCommonData.entrance, play->roomNum, playerParams,
                                  &player->actor.world.pos, player->actor.shape.rot.y);
    }
}
}
