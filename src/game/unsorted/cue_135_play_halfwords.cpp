/* armcc 5.04 b82 matched TU. */
/* FUN_002cd774 (0x2CD774): while its cue on channel 135 starts, sets the play state's halfword at +0xCDFC for the cue
 * 10, and for the others the one at +0xCDF8, with a sound; clears both without a cue. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_002cd774(Actor* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, 0x87)) {
        CsCmdActorCue* cue = play->csCtx.actorCues[Cutscene_GetCueChannel(play, 0x87)];

        if (cue->startFrame == play->csCtx.curFrame) {
            if (play->csCtx.actorCues[Cutscene_GetCueChannel(play, 0x87)]->id == 10) {
                play->unk_CDFC = 1;
            } else {
                play->unk_CDF8 = 1;
                Actor_PlaySfx(self, 0x10003BA);
            }
        }
    } else {
        play->unk_CDF8 = 0;
        play->unk_CDFC = 0;
    }
}
}
