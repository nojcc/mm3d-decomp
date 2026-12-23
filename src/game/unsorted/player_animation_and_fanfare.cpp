/* armcc 5.04 b82 matched TU. */
/* FUN_003e07f0 (0x3E07F0): updates the player's animation, and at the frame 20 of one gives the notebook its event.
 * Written from the game's code. */
#include "global.h"

extern "C" {

static inline s32 PlayerAnimation_Update(PlayState* play, SkelAnime* skelAnime) {
    return skelAnime->vfunc_20(play);
}

void FUN_003e07f0(PlayState* play, Player* player) {
    PlayerAnimation_Update(play, &player->skelAnime);
    if (player->actor.id == 244 && FUN_004cfac0(&player->skelAnime, 20.0f, 2.0f / 3.0f)) {
        player->unk_11E92 = 58;
        Message_BombersNotebookQueueEvent(play, 37, -1);
        Audio_PlayFanfare(0x1000037, 1);
    }
}
}
