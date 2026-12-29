/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kakasi/z_en_kakasi.c.
 * EnKakasi_TimeSkipDialogue as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Kakasi/z_en_kakasi.h"

extern "C" {

void EnKakasi_TimeSkipDialogue(EnKakasi* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((gCommonData.respawnFlag != -4) && (gCommonData.respawnFlag != -8)) {
        if ((CURRENT_TIME != CLOCK_TIME(6, 0)) && (CURRENT_TIME != CLOCK_TIME(18, 0)) && !CHECK_EVENTINF(EVENTINF_17)) {

            if (self->actor.textId == 0) {
                self->actor.textId = 0x1653;
                CLEAR_WEEKEVENTREG(WEEKEVENTREG_83_01);
                self->talkState = TEXT_STATE_EVENT;
                player->stateFlags1 |= PLAYER_STATE1_20;
                self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            }

            if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
                player->stateFlags1 &= ~PLAYER_STATE1_20;
                self->unkState196 = 2;
                self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
                self->actionFunc = FUN_0037bc00;
            } else {
                Actor_OfferTalkExchange(&self->actor, play, 9999.9f, 9999.9f, PLAYER_IA_MINUS1);
            }
        }
    }
}
}
