/* armcc 5.04 b82 matched TU. */
/* FUN_0023a450 (0x23A450): starts the player's action FUN_00239c2c with the animation for what is held. Written
 * from the game's code. */
#include "global.h"

extern "C" {

extern s32 D_0068E024[][PLAYER_ANIMTYPE_MAX];

void FUN_0023a450(Player* player, PlayState* play) {
    FUN_001d2ec8(play, player, (void*)FUN_00239c2c, 0);
    FUN_0022c284(play, player, D_0068E024[34][player->modelAnimType]);
    player->stateFlags2 |= 0x10;
}
}
