/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bom_Bowl_Man/z_en_bom_bowl_man.c.
 * func_809C5AA4, in its own unit so the matched functions in z_en_bom_bowl_man.cpp are left alone. `this` is `self`. */
#include "game/actors/En_Bom_Bowl_Man/z_en_bom_bowl_man.h"

extern "C" {

void func_809C5AA4(EnBomBowlMan* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (self->unk_2F6 == ENBOMBOWLMAN_F0_0) {
            self->actionFunc = func_809C4DA4;
        } else {
            self->actionFunc = func_809C5598;
        }
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 400.0f, 400.0f, PLAYER_IA_MINUS1);
    }
}
}
