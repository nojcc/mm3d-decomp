/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_In/z_en_in.c.
 * FUN_003b96d0, mm's func_808F3CD4, in its own unit so the static of z_en_in_2.cpp stays inlined.
 * `this` is `self`. The offer is 9999 (mm's 200) with PLAYER_IA_MINUS1. */
#include "game/actors/En_In/z_en_in.h"

extern "C" {

void FUN_003b96d0(EnIn* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->unkF54 = 1;
        self->actionFunc = func_808F5A94;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 9999.0f, PLAYER_IA_MINUS1);
    }
}
}
