/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c.
 * The body is mm's func_80ADBC60. This address is already named func_80ADBCE4.
 * Its own file, so the one-caller helpers in the earlier units stay inlined.
 * MM3D's: the offer distance is 400 and the item is PLAYER_IA_MINUS1. The text ids are
 * sEnSellnutsExchangeTextIds, loaded unsigned, and the accepted talk continues at func_80ADB0D8. */
#include "game/actors/En_Sellnuts/z_en_sellnuts.h"

extern "C" {

void func_80ADBCE4(EnSellnuts* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, self->unk_340, &self->actor);
        self->actionFunc = func_80ADB0D8;
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
        self->unk_340 = sEnSellnutsExchangeTextIds[(u16)self->unk_33A];
    }
}
}
