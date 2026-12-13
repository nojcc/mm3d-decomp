/* armcc 5.04 b82. NON_MATCHING: see func_80ADF730. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Takaraya/z_en_takaraya.c.
 * func_80ADF730, in its own unit so the statics in the other units stay inlined.
 * `this` is `self`.
 * MM3D's: the skeleton update is FUN_004cfab0, and accepting the offer stores func_80ADF7CC. */
#include "game/actors/En_Takaraya/z_en_takaraya.h"

extern "C" {

#ifdef NON_MATCHING
// 4 off, same length. The flag clear writebacks r4, so the action is stored from that adjusted base.
void func_80ADF730(EnTakaraya* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = func_80ADF7CC;
    } else {
        self->formSwitchFlag = GET_PLAYER_FORM + self->switchFlag;
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
#endif
}
