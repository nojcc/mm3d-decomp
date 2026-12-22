/* armcc 5.04 b82 matched TU. */
/* FUN_0056ad84 (0x56AD84): offers to talk while the player is near and facing it. Written from the game's code. */
#include "game/actors/En_Talk/z_en_talk.h"

extern "C" {

void FUN_0056ad84(EnTalk* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = FUN_005676b0;
        return;
    }
    if ((self->actor.xzDistToPlayer < 40.0f) && Player_IsFacingActor(&self->actor, 0x3000, play)) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
}
