/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Akindonuts/z_en_akindonuts.c.
 * func_80BEF4B8, in its own unit so the statics in z_en_akindonuts.cpp stay inlined. `this` is `self`.
 * The offer is 400 with PLAYER_IA_MINUS1. */
#include "game/actors/En_Akindonuts/z_en_akindonuts.h"

extern "C" {

void func_80BEF4B8(EnAkindonuts* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_2DC(self, play);
        self->actionFunc = func_80BEEFA8;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}
}
