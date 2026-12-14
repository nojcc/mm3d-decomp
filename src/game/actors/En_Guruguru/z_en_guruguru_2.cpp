/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Guruguru/z_en_guruguru.c.
 * func_80BC7520, in its own unit so the text table of z_en_guruguru.cpp stays where it is.
 * `this` is `self`. The skeleton update is FUN_004cfab0. The offer is 400 and 400 with PLAYER_IA_MINUS1. */
#include "game/actors/En_Guruguru/z_en_guruguru.h"

extern "C" {

void func_80BC7520(EnGuruguru* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80BC7068;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 400.0f, 400.0f, PLAYER_IA_MINUS1);
    }
}
}
