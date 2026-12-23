/* armcc 5.04 b82 matched TU. */
/* Player_UpdateOverrideInput (0x449F4C): Player_UpdateOverrideInput: walks the player along a list of points. Written
 * from the game's code. */
#include "global.h"

extern "C" {

s32 Player_UpdateOverrideInput(PlayState* play, struct PlayerOverrideInputEntry* entry, f32 distance) {
    if (entry->curPoint < entry->numPoints) {
        Player* player = GET_PLAYER(play);
        Vec3f targetPos;
        f32 dist;

        Math_Vec3s_ToVec3f(&targetPos, &entry->targetPosList[entry->curPoint]);
        Actor_SetControlStickData(play, &play->overrideInput, distance,
                                  Math_Vec3f_Yaw(&player->actor.world.pos, &targetPos));
        play->isOverrideInputOn = true;
        dist = Math_Vec3f_DistXZ(&player->actor.world.pos, &targetPos);
        if (fabsf(player->actor.world.pos.y - targetPos.y) < 50.0f && dist < distance) {
            entry->curPoint++;
        }
        return false;
    }
    return true;
}
}
