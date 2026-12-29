/* armcc 5.04 b82 matched TU. */
/* FUN_00355fc0 (0x355FC0): offers to talk while the player is near. Written from the game's code. */
#include "game/actors/En_Fsn/z_en_fsn.h"

extern "C" {

void FUN_00355fc0(EnFsn* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, (GameState*)play)) {
        self->textId = 0;
        EnFsn_HandleConversationBackroom(self, play);
        self->actionFunc = FUN_003208fc;
    } else if (self->actor.xzDistToPlayer < 100.0f || self->actor.isLockedOn) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}
}
