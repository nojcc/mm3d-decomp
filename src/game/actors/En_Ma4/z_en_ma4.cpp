/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma4/z_en_ma4.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnMa4_SetupDialogueHandler is
 * static: MM3D inlines it. */
#include "game/actors/En_Ma4/z_en_ma4.h"

extern "C" {

static void EnMa4_SetupDialogueHandler(EnMa4* self) {
    if (self->type != MA4_TYPE_ALIENS_WON) {
        EnMa4_ChangeAnim(self, ENMA4_ANIM_1);
    } else {
        EnMa4_ChangeAnim(self, ENMA4_ANIM_15);
    }
    self->actionFunc = EnMa4_DialogueHandler;
}

void EnMa4_EndEponasSongCs(EnMa4* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        Message_StartTextbox(play, 0x334C, &self->actor);
        self->textId = 0x334C;
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        EnMa4_SetupDialogueHandler(self);
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 200.0f, PLAYER_IA_MINUS1);
    }
}
}
