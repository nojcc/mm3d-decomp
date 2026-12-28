/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Item_Etcetera/z_item_etcetera.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's
 * destroy. */
#include "game/actors/Item_Etcetera/z_item_etcetera.h"

extern "C" {

void func_8092009C(ItemEtcetera* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        Actor_Kill(&self->actor);
        return;
    }

    Actor_OfferGetItem(&self->actor, play, self->getItemId, 30.0f, 50.0f);
}

void FUN_0025ad58(ItemEtcetera* self, PlayState* play) {
    if (Flags_GetTreasure(play, ITEMETCETERA_GET_TREASUREFLAG(&self->actor))) {
        Actor_Kill(&self->actor);
    }
}

// 0x48E6D0, mm's ItemEtcetera_Destroy by the destroy slot of the actor's profile (0x6885B4); mm's is empty, MM3D's
// frees the model.
void FUN_0048e6d0(Actor* thisx, PlayState* play) {
    ItemEtcetera* self = (ItemEtcetera*)thisx;

    FUN_00511728(&self->model);
}

// 0x4C3370, mm's ItemEtcetera_Update by the update slot of the actor's profile (0x6885B4).
void FUN_004c3370(Actor* thisx, PlayState* play) {
    ItemEtcetera* self = (ItemEtcetera*)thisx;

    self->actionFunc(self, play);
}
}
