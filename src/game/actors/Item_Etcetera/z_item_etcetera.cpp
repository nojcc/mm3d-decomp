/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Item_Etcetera/z_item_etcetera.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Item_Etcetera/z_item_etcetera.h"

extern "C" {

void func_8092009C(ItemEtcetera* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        Actor_Kill(&self->actor);
        return;
    }

    Actor_OfferGetItem(&self->actor, play, self->getItemId, 30.0f, 50.0f);
}

void func_809200F8(ItemEtcetera* self, PlayState* play) {
    if (Flags_GetTreasure(play, ITEMETCETERA_GET_TREASUREFLAG(&self->actor))) {
        Actor_Kill(&self->actor);
    }
}
}
