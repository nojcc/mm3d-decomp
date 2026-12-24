/* armcc 5.04 b82 matched TU. */
/* FUN_00508484 (0x508484): sets the player's PLAYER_STATE1_100000 once in a minigame, after FUN_001dd0e0. Written
 * from the game's code. */
#include "global.h"

extern "C" {

void FUN_00508484(Player* player, PlayState* play) {
    if (gCommonData.minigameStatus == 1 && !(player->stateFlags1 & PLAYER_STATE1_100000) && !FUN_001f8e18(player)) {
        FUN_001dd0e0(play, player, 1);
        player->stateFlags1 |= PLAYER_STATE1_100000;
    }
}
}
