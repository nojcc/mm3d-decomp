/* armcc 5.04 b82 matched TU. */
/* FUN_0059c06c (0x59C06C): whether the player's action function is FUN_0021ba40 and its melee weapon state is 1.
 * Written from the game's code.
 * FUN_0059c340 (0x59C340): whether the action function is that one. */
#include "global.h"

extern "C" {

void FUN_0021ba40(Player* self, PlayState* play); // 0x21BA40, not read yet

bool FUN_0059c06c(Player* player) {
    if (player->actionFunc == FUN_0021ba40 && player->meleeWeaponState == 1) {
        return true;
    }
    return false;
}

s32 FUN_0059c340(Player* player) {
    return player->actionFunc == FUN_0021ba40;
}
}
