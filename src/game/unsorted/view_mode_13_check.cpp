/* armcc 5.04 b82 matched TU. */
/* FUN_002105e4 (0x2105E4): whether the player's view cannot change to the camera's mode 13: false while climbing or
 * with the view locked. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_002105e4(Player* player, PlayState* play) {
    if (!func_800B7128(player) || play->actorCtx.reticleSpinCounter != 0) {
        return false;
    }
    if (!FUN_0022b62c(player) && player->viewMode != 3 && Camera_CheckValidMode(Play_GetCamera(play, 0), 13)) {
        return false;
    }
    return true;
}
}
