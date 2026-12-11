/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * EnTrt_BuyItemWithFanfare in its own unit so it does not reschedule the matched functions in z_en_trt.cpp.
 * While textId is 0x881 the offer uses cursor 2, then the cursor is cleared. */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

#ifdef NON_MATCHING
// One short, 15 off. The zero is hoisted; the game materialises it for the parent clear and again for the cursor.
void EnTrt_BuyItemWithFanfare(EnTrt* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actionFunc = EnTrt_SetupItemGiven;
    } else {
        if (self->textId == 0x881) {
            self->cursorIndex = 2;
        }
        Actor_OfferGetItem(&self->actor, play, self->items[self->cursorIndex]->getItemId, 300.0f, 300.0f);
        if (self->textId == 0x881) {
            self->cursorIndex = 0;
        }
    }
}
#endif
}
