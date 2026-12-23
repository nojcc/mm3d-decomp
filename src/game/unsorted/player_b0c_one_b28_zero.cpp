/* armcc 5.04 b82 matched TU. */
/* FUN_004cfb98 (0x4CFB98): sets the player's float at +0x11E70 to 1 and clears the halfword at +0x11E8C. Written from
 * the game's code. */
#include "global.h"

extern "C" {

void FUN_004cfb98(void* arg0, Player* player) {
    player->unk_B0C = 1.0f;
    player->unk_B28 = 0;
}
}
