/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Aob_01/z_en_aob_01.c.
 * EnAob01_AfterRace_AskToPlayAgain, in its own unit so the statics in z_en_aob_01.cpp stay inlined there.
 * `this` is `self`. */
#include "game/actors/En_Aob_01/z_en_aob_01.h"

extern "C" {

void EnAob01_AfterRace_AskToPlayAgain(EnAob01* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->textId = 0x354C;
        Message_ContinueTextbox(play, self->textId);
        self->actionFunc = EnAob01_BeforeRace_RespondToPlayAgainQuestion;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}
}
