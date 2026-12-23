/* armcc 5.04 b82 matched TU. */
/* FUN_004e7928 (0x4E7928): waits for the player to talk, then starts func_808F5A94. Written from the game's code. */
#include "global.h"
#include "game/actors/En_In/z_en_in.h"

extern "C" {

void FUN_004e7928(EnIn* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, (struct GameState*)play)) {
        self->actor.flags &= ~0x10000;
        self->unkF54 = 1;
        EnIn_ChangeAnim(&self->skelAnime, 22);
        self->actionFunc = func_808F5A94;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 9999.0f, -1);
    }
}
}
