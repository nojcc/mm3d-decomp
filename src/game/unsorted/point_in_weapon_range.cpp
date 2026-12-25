/* armcc 5.04 b82 matched TU. */
/* FUN_004e7edc (0x4E7EDC): whether the player's raised weapon is within a range of a point and not under it. Written
 * from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_004e7edc(PlayState* play, Vec3f* pos, f32 xzRange, f32 yRange) {
    Player* player = GET_PLAYER(play);
    Vec3f diff;
    if (player->heldItemAction == 7 && player->unk_B28 != 0) {
        Math_Vec3f_Diff(&player->meleeWeaponInfo[0].tip, pos, &diff);
        f32 distSq = SQ(diff.x) + SQ(diff.z);
        if (distSq <= SQ(xzRange) && diff.y >= 0.0f && diff.y <= yRange) {
            return true;
        }
    }
    return false;
}
}
