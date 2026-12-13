/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * EnTrt_PayForMushroom. Its own file, so the other units' statics stay inlined.
 * MM3D's: the bottle is emptied with Player_UpdateBottleHeld, and the offer is GI_RUPEE_RED at 300. */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

void EnTrt_PayForMushroom(EnTrt* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        Player_UpdateBottleHeld(play, GET_PLAYER(play), ITEM_BOTTLE, PLAYER_IA_BOTTLE_EMPTY);
        self->actionFunc = EnTrt_SetupItemGiven;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_RUPEE_RED, 300.0f, 300.0f);
    }
}
}
