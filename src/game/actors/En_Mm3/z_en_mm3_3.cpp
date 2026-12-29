/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mm3/z_en_mm3.c
 * func_80A6FE30 in its own unit so it does not reschedule the matched functions in z_en_mm3.cpp. func_80A6FED8 is
 * static: MM3D inlines it. The purple rupee is MM3D's id, 0xBA (0x324EAC). */
#include "game/actors/En_Mm3/z_en_mm3.h"

extern "C" {

static void func_80A6FED8(EnMm3* self) {
    self->actionFunc = func_80A6FEEC;
}

void func_80A6FE30(EnMm3* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_POSTMAN_COUNTING_GAME_HEART_PIECE)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_POSTMAN_COUNTING_GAME_HEART_PIECE);
        }
        self->actor.parent = NULL;
        func_80A6FED8(self);
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_POSTMAN_COUNTING_GAME_HEART_PIECE)) {
        Actor_OfferGetItem(&self->actor, play, GI_RUPEE_PURPLE, 500.0f, 100.0f);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_HEART_PIECE, 500.0f, 100.0f);
    }
}
}
