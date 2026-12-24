/* armcc 5.04 b82 matched TU. */
/* FUN_0020343c (0x20343C): calls FUN_0020bea8, FUN_00211734 and FUN_001dd0e0 (with 92) with itself and Link, and
 * returns 1. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0020bea8(PlayState* play, Player* player); // 0x20BEA8
void FUN_00211734(PlayState* play, Player* player); // 0x211734

s32 FUN_0020343c(PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_0020bea8(play, player);
    FUN_00211734(play, player);
    FUN_001dd0e0(play, player, 92);
    return 1;
}
}
