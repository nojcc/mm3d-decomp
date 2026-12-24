/* armcc 5.04 b82 matched TU. */
/* FUN_00373fc0 (0x373FC0): calls FUN_0040e820 with a clear argument, or updates the player's skeleton. Written
 * from the game's code. */
#include "global.h"

extern "C" {

static inline s32 SkelAnime_Update(SkelAnime* skelAnime, PlayState* play) {
    return skelAnime->vfunc_20(play);
}

void FUN_00373fc0(PlayState* play, Player* player) {
    if (func_801242B4(player)) {
        FUN_0040e820(play, player, 0);
    } else {
        SkelAnime_Update(&player->skelAnime, play);
    }
}
}
