/* armcc 5.04 b82 matched TU. */
/* FUN_0059c3f0 (0x59C3F0): the tip of the player's melee weapon, or the origin while his scale is negative:
 * FUN_0020d8ec's first point, copied through core registers (0x59C430 to 0x59C444), so CopyF32 for each of its three
 * floats. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0059c3f0(Player* player, Vec3f* pos) {
    Vec3f points[3];

    if (player->actor.scale.y >= 0.0f) {
        FUN_0020d8ec(player, FUN_00239320(player->skelAnime.model, 17), points);
        CopyF32(&pos->x, &points[0].x);
        CopyF32(&pos->y, &points[0].y);
        CopyF32(&pos->z, &points[0].z);
    } else {
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
}
}
