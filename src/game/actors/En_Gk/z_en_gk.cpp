/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gk/z_en_gk.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Gk/z_en_gk.h"

extern "C" {

void func_80B525E0(EnGk* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_31C = 0xE92;
        Message_StartTextbox(play, self->unk_31C, &self->actor);
        self->actionFunc = func_80B52430;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}
}
