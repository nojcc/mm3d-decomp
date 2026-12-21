/* armcc 5.04 b82 matched TU. */
/* FUN_00231044 (0x231044): true while the player has health left or is already dead (PLAYER_STATE1_DEAD); the callers
 * include Item_Give and EnElforg_FreeFloating. Written from the game's code: no zeldaret counterpart. No assert string
 * names the file, so the name is a placeholder. */
#include "global.h"

extern "C" s32 FUN_00231044(PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((gCommonData.save.health != 0) || (player->stateFlags1 & PLAYER_STATE1_DEAD)) {
        return true;
    }
    return false;
}
