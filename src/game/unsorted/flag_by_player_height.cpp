/* armcc 5.04 b82 matched TU. */
/* FUN_00502bc8 (0x502BC8): in the room 5 sets the bit 2 of D_006890F4's flags 5 while the player is at 80 or higher,
 * and clears it below. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_00502bc8(PlayState* play) {
    if (play->roomNum == 5) {
        Player* player = GET_PLAYER(play);

        if (player->actor.world.pos.y >= 80.0f) {
            D_006890F4.flags[5].unk_0 |= 2;
        } else {
            D_006890F4.flags[5].unk_0 &= ~2;
        }
    }
}
}
