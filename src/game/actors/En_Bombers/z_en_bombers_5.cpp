/* armcc 5.04 b82 matched TU. */
/* FUN_004eebf4 (0x4EEBF4), MM3D's action of the Bombers: offers to talk, and when the message is over clears the head
 * targets and goes back to walking about (FUN_0030bdb8, mm's EnBombers_SetupNpcBehavior). Written from the game's
 * code. */
#include "game/actors/En_Bombers/z_en_bombers.h"
#include "z3Dmessage.h"

extern "C" {

void FUN_004eebf4(EnBombers* self, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                Message_CloseTextbox(play);
                self->headRotTargetX = 0;
                self->headRotTargetZ = 0;
                FUN_0030bdb8(self);
            }
            break;
        case TEXT_STATE_NONE:
        case TEXT_STATE_CLOSING:
            if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
                self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            } else {
                Actor_OfferTalk(&self->actor, play, 160.0f);
            }
            break;
    }
}
}
