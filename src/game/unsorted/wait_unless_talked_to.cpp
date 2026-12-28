/* armcc 5.04 b82 matched TU. */
/* FUN_003b8b84 (0x3B8B84): goes back to waiting unless the player talks to it. Written from the game's code. */
#include "game/actors/En_Fsn/z_en_fsn.h"

extern "C" {

void FUN_003b8b84(EnFsn* self, PlayState* play) {
    if (self->cutsceneState == ENFSN_CUTSCENESTATE_STOPPED) {
        Actor_TalkOfferAccepted(&self->actor, (struct GameState*)play);
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, -1);
        if (!(self->actor.params & 1)) {
            self->actor.textId = 0;
        }
        self->actionFunc = FUN_002dd394;
    }
}
}
