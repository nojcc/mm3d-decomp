/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Talk/z_en_talk.c.
 * func_80BDE090. `this` is `self`. */
#include "game/actors/En_Talk/z_en_talk.h"

extern "C" {

void func_80BDE090(EnTalk* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80BDE058;
        return;
    }

    if (((self->actor.xzDistToPlayer < 40.0f) && Player_IsFacingActor(&self->actor, 0x3000, play)) ||
        self->actor.isLockedOn) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}

void func_80BDE058(EnTalk* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        self->actionFunc = func_80BDE090;
    }
}
}
