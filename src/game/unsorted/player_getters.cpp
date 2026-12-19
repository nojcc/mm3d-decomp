/* armcc 5.04 b82 matched TU. */
/* The player's getters that mm reads as fields: FUN_0022323c is &player->bodyPartsPos[index] (MM3D only; Goht's
 * flashes read it). Written from the game's code. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

Vec3f* FUN_0022323c(Player* player, s32 index) {
    return &player->bodyPartsPos[index];
}
}
