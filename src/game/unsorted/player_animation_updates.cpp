/* armcc 5.04 b82 matched TU. */
/* FUN_0023bd34 (0x23BD34), FUN_003b7a04 (0x3B7A04) and FUN_004ac250 (0x4AC250): each updates the player's skeleton
 * with the play state, as mm's PlayerAnimation_Update; then the first changes the player's action once the
 * animation ends and unk_B28 is 0, the second sets a state flag, and the third stops cutscene 125 once the
 * animation ends. Written from the game's code. */
#include "global.h"

static inline s32 PlayerAnimation_Update(PlayState* play, SkelAnime* skelAnime) {
    return skelAnime->vfunc_20(play);
}

extern "C" {

void FUN_0023bd34(Player* self, PlayState* play2) {
    PlayState* play = play2;

    if (PlayerAnimation_Update(play, &self->skelAnime) && (self->unk_B28 == 0)) {
        FUN_001de070(self, play);
    }
}

void FUN_003b7a04(PlayState* play, Player* self) {
    PlayerAnimation_Update(play, &self->skelAnime);
    self->stateFlags2 |= 0x1000000;
}

void FUN_004ac250(PlayState* play, Player* self) {
    if (PlayerAnimation_Update(play, &self->skelAnime) && (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_DOOR)) {
        CutsceneManager_Stop(CS_ID_GLOBAL_DOOR);
    }
}
}
