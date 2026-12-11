/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Mm3/z_en_mm3.c.
 * func_80A6FE30 in its own unit so it does not reschedule the matched functions in z_en_mm3.cpp. mm's func_80A6FED8
 * inlines to the store of func_80A6FEEC. The purple rupee is GI_RUPEE_PURPLE, 0xBA. */
#include "game/actors/En_Mm3/z_en_mm3.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off, same size. The parent clear and the action store share one base: armcc writebacks the parent
// offset and stores the action from there. The game keeps this in r4 and loads the action after the parent clear.
void func_80A6FE30(EnMm3* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_POSTMAN_COUNTING_GAME_HEART_PIECE)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_POSTMAN_COUNTING_GAME_HEART_PIECE);
        }
        self->actor.parent = NULL;
        self->actionFunc = func_80A6FEEC;
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_POSTMAN_COUNTING_GAME_HEART_PIECE)) {
        Actor_OfferGetItem(&self->actor, play, GI_RUPEE_PURPLE, 500.0f, 100.0f);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_HEART_PIECE, 500.0f, 100.0f);
    }
}
#endif
}
