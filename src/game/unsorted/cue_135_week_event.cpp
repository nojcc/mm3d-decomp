/* armcc 5.04 b82 matched TU. */
/* FUN_0033ef78 (0x33EF78): when its cue on channel 135 starts with the id 2, sets week event 20_02 and goes to its next
 * action. Written from the game's code. */
#include "game/actors/Dm_Char01/z_dm_char01.h"

extern "C" {

void FUN_0033ef78(DmChar01* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, 0x87)) {
        CsCmdActorCue* cue = play->csCtx.actorCues[Cutscene_GetCueChannel(play, 0x87)];

        if (play->csCtx.curFrame == cue->startFrame && cue->id == 2) {
            gCommonData.save.weekEventReg[20] |= 2;
            self->actionFunc = func_80AA90AC;
        }
    }
}
}
