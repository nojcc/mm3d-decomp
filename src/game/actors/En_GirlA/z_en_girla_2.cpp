/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_GirlA/z_en_girla.c.
 * EnGirlA_BuyBombchus, in its own unit so the static in z_en_girla.cpp stays inlined. `this` is `self`.
 * Ten bombchus are item 0x98. */
#include "game/actors/En_GirlA/z_en_girla.h"

#define ITEM_BOMBCHUS_10 0x98

extern "C" {

void EnGirlA_BuyBombchus(PlayState* play, EnGirlA* self) {
    if (self->itemParams == 10) {
        Item_Give(play, ITEM_BOMBCHUS_10);
    }
    Rupees_ChangeBy(-play->msgCtx.firstChoicePrice);
}
}
