/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sob1/z_en_sob1.c.
 * EnSob1_BuyItemWithFanfare, in its own unit so the matched functions that inline EnSob1_SetupAction are left alone.
 * The candidate list named this EnOssan_BuyItemWithFanfare; it is the bomb-shop clerk's. `this` is `self`.
 * The offer is 300 and 300. */
#include "game/actors/En_Sob1/z_en_sob1.h"

extern "C" {

static void EnSob1_SetupAction(EnSob1* self, EnSob1ActionFunc action) {
    self->actionFunc = action;
}

void EnSob1_BuyItemWithFanfare(EnSob1* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        EnSob1_SetupAction(self, EnSob1_SetupItemPurchased);
    } else {
        Actor_OfferGetItem(&self->actor, play, self->items[self->cursorIndex]->getItemId, 300.0f, 300.0f);
    }
}
}
