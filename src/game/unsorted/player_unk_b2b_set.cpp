/* armcc 5.04 b82 matched TU. */
/* FUN_004939c4 (0x4939C4): sets the player's unk_B2B (mm's name, at +0x11E91). Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004939c4(PlayState* play, u8 value) {
    Player* player = GET_PLAYER(play);

    player->unk_B2B = value;
}
}
