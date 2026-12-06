/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dno/z_en_dno.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the reach of the item offer,
 * which is 120.0f in MM3D (60.0f in mm). */
#include "game/actors/En_Dno/z_en_dno.h"

extern "C" {

void func_80A72BA4(EnDno* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        self->actionFunc = func_80A72598;
    } else {
        Actor_OfferGetItem(&self->actor, play, self->getItemId, 120.0f, 120.0f);
    }
}
}
