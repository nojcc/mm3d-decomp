/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_In/z_en_in.c.
 * The out-of-line copy of mm's func_808F3AD4. The same body is FUN_003b9678 in z_en_in.cpp; this address is its own
 * copy, so it stays in its own unit. The talk radius is 9999 in MM3D where the N64 game has 200.
 * Named FUN_003b9728: the shape is shared with other game copies. `this` is `self`. */
#include "game/actors/En_In/z_en_in.h"

extern "C" {

void FUN_003b9728(EnIn* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->unkF54 = 1;
        self->actionFunc = func_808F5A94;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 9999.0f, PLAYER_IA_MINUS1);
    }
}
}
