/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ms/z_en_ms.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the actor's parent, which MM3D
 * clears once the talk starts. */
#include "game/actors/En_Ms/z_en_ms.h"

extern "C" {

void EnMs_TalkAfterPurchase(EnMs* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_ContinueTextbox(play, 0x936);
        self->actor.parent = NULL;
        self->actionFunc = EnMs_Talk;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, self->actor.xzDistToPlayer, self->actor.playerHeightRel,
                                PLAYER_IA_MINUS1);
    }
}

void EnMs_Sell(EnMs* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.textId = 0;
        Actor_OfferTalkExchange(&self->actor, play, self->actor.xzDistToPlayer, self->actor.playerHeightRel,
                                PLAYER_IA_NONE);
        self->actionFunc = EnMs_TalkAfterPurchase;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_MAGIC_BEANS, self->actor.xzDistToPlayer, self->actor.playerHeightRel);
    }
}
}
