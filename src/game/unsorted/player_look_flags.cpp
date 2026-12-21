/* armcc 5.04 b82 matched TU. */
/* FUN_0046bf94 (0x46BF94): sets PLAYER_LOOK_200 in the player's lookFlags (+0x129BC, docs/motion.md) when there is a
 * player; FUN_00412484 (0x412484) clears it the same way. Written from the game's code: no zeldaret counterpart. No
 * assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

void FUN_00412484(PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player != NULL) {
        player->lookFlags &= ~PLAYER_LOOK_200;
    }
}

void FUN_0046bf94(PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player != NULL) {
        player->lookFlags |= PLAYER_LOOK_200;
    }
}
}
