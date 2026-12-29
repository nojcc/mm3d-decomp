/* armcc 5.04 b82 matched TU. */
/* FUN_0059c3f0 (0x59C3F0): the tip of the player's melee weapon, or the origin while his scale is negative:
 * FUN_0020d8ec's first point, copied through core registers (0x59C430 to 0x59C444), so CopyVec3f. Written from the
 * game's code. */
#include "global.h"
#include "copy_vec3f.h"

extern "C" {

void FUN_0059c3f0(Player* player, Vec3f* pos) {
    Vec3f points[3];

    if (player->actor.scale.y >= 0.0f) {
        FUN_0020d8ec(player, FUN_00239320(player->skelAnime.model, 17), points);
        CopyVec3f(pos, &points[0]);
    } else {
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
}
}
