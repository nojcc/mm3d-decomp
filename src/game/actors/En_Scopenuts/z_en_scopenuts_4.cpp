/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Scopenuts/z_en_scopenuts.c.
 * func_80BCB980. Its own file, so the other units' statics stay inlined.
 * MM3D's: the text is 0x1637, bit 0 of unk_328 is set, and the offer distance is 400. */
#include "game/actors/En_Scopenuts/z_en_scopenuts.h"

extern "C" {

void func_80BCB980(EnScopenuts* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->unk_33C = 0x1637;
        self->unk_328 |= 1;
        Message_StartTextbox(play, self->unk_33C, &self->actor);
        self->actionFunc = func_80BCB6D0;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}
}
