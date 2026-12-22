/* armcc 5.04 b82 matched TU. */
/* FUN_004ada0c (0x4ADA0C): whether the player is in human form with the shield in the right hand and the mirror shield
 * equipped. Written from the game's code. */
#include "global.h"

extern "C" {

bool FUN_004ada0c(PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->transformation == PLAYER_FORM_HUMAN && player->rightHandType == PLAYER_MODELTYPE_RH_SHIELD &&
        player->currentShield == PLAYER_SHIELD_MIRROR_SHIELD) {
        return true;
    }
    return false;
}
}
