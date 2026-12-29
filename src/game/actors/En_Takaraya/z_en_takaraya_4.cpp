/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Takaraya/z_en_takaraya.c.
 * func_80ADF730, in its own unit so the statics in the other units stay inlined.
 * `this` is `self`.
 * MM3D's: the skeleton update is FUN_004cfab0 (0x2A8238). func_80ADF7B8 is static: MM3D inlines it (0x2A825C). */
#include "game/actors/En_Takaraya/z_en_takaraya.h"

extern "C" {

static void func_80ADF7B8(EnTakaraya* self) {
    self->actionFunc = func_80ADF7CC;
}

void func_80ADF730(EnTakaraya* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        func_80ADF7B8(self);
    } else {
        self->formSwitchFlag = GET_PLAYER_FORM + self->switchFlag;
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
}
