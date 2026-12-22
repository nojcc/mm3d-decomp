/* armcc 5.04 b82 matched TU. */
/* FUN_0033ef78 (0x33EF78): when its cue on channel 135 starts with the id 2, sets week event 20_02 and goes to its next
 * action. Written from the game's code. */
#include "global.h"

typedef struct Unk33EF78 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1D7C];
    /* 0x1F74 */ void* actionFunc;
} Unk33EF78;

extern "C" {

void FUN_0033ef78(Unk33EF78* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, 0x87)) {
        CsCmdActorCue* cue = play->csCtx.actorCues[Cutscene_GetCueChannel(play, 0x87)];

        if (play->csCtx.curFrame == cue->startFrame && cue->id == 2) {
            gCommonData.save.weekEventReg[20] |= 2;
            self->actionFunc = (void*)FUN_002cb3e8;
        }
    }
}
}
