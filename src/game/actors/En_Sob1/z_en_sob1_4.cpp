/* armcc 5.04 b82 matched TU. */
/* FUN_002eb000 (0x2EB000): as mm's EnSob1_EndInteraction: once the message ends, closes it and goes back to idle.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/En_Sob1/z_en_sob1.h"

extern "C" {

static inline void EndInteraction(EnSob1* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->cutsceneState == ENSOB1_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        self->cutsceneState = ENSOB1_CUTSCENESTATE_STOPPED;
    }
    Actor_TalkOfferAccepted(&self->actor, (struct GameState*)play);
    FUN_001d17fc(MessageMgr_Get()->window, 1);
    Interface_SetHudVisibility(50);
    self->drawCursor = 0;
    self->stickLeftPrompt.isEnabled = false;
    self->stickRightPrompt.isEnabled = false;
    player->stateFlags2 &= ~0x20000000;
    play->interfaceCtx.bButtonInterfaceDoActionActive = 0;
    play->interfaceCtx.bButtonInterfaceDoAction = 0;
    self->actionFunc = EnSob1_Idle;
}

void FUN_002eb000(EnSob1* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == 6 && Message_ShouldAdvance(play)) {
        EndInteraction(self, play);
    }
}
}
