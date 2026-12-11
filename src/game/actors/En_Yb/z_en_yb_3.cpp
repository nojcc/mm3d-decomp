/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Yb/z_en_yb.c.
 * EnYb_TeachingDanceFinish in its own unit so it does not reschedule the matched functions in z_en_yb.cpp.
 * Its copies of EnYb_UpdateAnimation and EnYb_EnableProximityMusic are static because the game inlines them. */
#include "game/actors/En_Yb/z_en_yb.h"

extern "C" {

static void EnYb_UpdateAnimation(EnYb* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
}

static void EnYb_EnableProximityMusic(EnYb* self) {
    Actor_PlaySeq_FlaggedKamaroDance(&self->actor);
}

void EnYb_TeachingDanceFinish(EnYb* self, PlayState* play) {
    EnYb_UpdateAnimation(self, play);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = EnYb_Talk;
        // Spread my dance across the world
        Message_StartTextbox(play, 0x147C, &self->actor);
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
    EnYb_EnableProximityMusic(self);
}
}
