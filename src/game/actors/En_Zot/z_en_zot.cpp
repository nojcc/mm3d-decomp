/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zot/z_en_zot.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Zot/z_en_zot.h"

extern "C" {

void func_80B975F8(EnZot* self, PlayState* play) {
    func_80B96D4C(self);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80B973BC;
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 10000.0f, 1000.0f, PLAYER_IA_NONE);
    }
}
}
