/* armcc 5.04 b82 matched TU. */
/* FUN_0046bedc (0x46BEDC): once no cutscene is running, sets 0x20 in the save's unk_12CB and removes its actor.
 * Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_0046bedc(Actor* thisx, PlayState* play) {
    if (CutsceneManager_GetCurrentCsId() == CS_ID_NONE) {
        gCommonData.save.unk_12CB |= 0x20;
        Actor_Kill(thisx);
    }
}
}
