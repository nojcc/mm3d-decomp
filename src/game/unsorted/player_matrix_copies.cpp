/* armcc 5.04 b82 matched TU. */
/* FUN_0059c09c (0x59C09C): copies the player's matrix at +0x11FA4 into the matrix its second argument points to.
 * FUN_0059c32c (0x59C32C): copies the player's shield matrix into the matrix its second argument points to. Written
 * from the game's code. */
#include "global.h"

extern "C" {

void FUN_0059c09c(Player* player, MtxF* dest) {
    FUN_001fe8a0(dest, &player->unk_11FA4);
}

void FUN_0059c32c(Player* player, MtxF* dest) {
    FUN_001fe8a0(dest, &player->shieldMf);
}
}
