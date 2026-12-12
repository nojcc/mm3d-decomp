/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * EnTrt_ShopkeeperGone. `this` is `self`. When the text id is 0x84A it sets bit 2 of
 * gCommonData.save.unk_12D1, and it clears play->unk_C535 with the transition. */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

void EnTrt_ShopkeeperGone(EnTrt* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);
    Player* player = GET_PLAYER(play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, self->textId, &self->actor);
    } else {
        if ((player->actor.world.pos.x >= -50.0f) && (player->actor.world.pos.x <= 50.0f) &&
            (player->actor.world.pos.z >= -19.0f) && (player->actor.world.pos.z <= 30.0f)) {
            Actor_OfferTalk(&self->actor, play, 200.0f);
        }
    }
    if ((talkState == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        if (self->textId == 0x84A) {
            gCommonData.save.unk_12D1 |= 2;
        }
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_WOODFALL_TEMPLE)) {
            play->nextEntrance = ENTRANCE(SOUTHERN_SWAMP_CLEARED, 5);
        } else {
            play->nextEntrance = ENTRANCE(SOUTHERN_SWAMP_POISONED, 5);
        }
        play->transitionType = TRANS_TYPE_64;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = TRANS_TYPE_64;
        play->transitionTrigger = TRANS_TRIGGER_START;
    }
}
}
