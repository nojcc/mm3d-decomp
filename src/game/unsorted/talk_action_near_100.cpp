/* armcc 5.04 b82 matched TU. */
/* FUN_00311c68 (0x311C68): once talked to, moves to FUN_0058635c; else offers to talk to a player within 100 who
 * faces it. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Sekihi/z_en_sekihi.h"

extern "C" {

void FUN_00311c68(Actor* thisx, PlayState* play) {
    EnSekihi* self = (EnSekihi*)thisx;

    if (Actor_TalkOfferAccepted(&self->dyna.actor, &play->state)) {
        self->actionFunc = FUN_0058635c;
    } else if ((self->dyna.actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->dyna.actor, 0x2600, play)) {
        Actor_OfferTalk(&self->dyna.actor, play, 120.0f);
    }
}
}
