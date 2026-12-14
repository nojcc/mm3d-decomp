/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * func_808D2D30, in its own unit so the statics in z_en_floormas.cpp stay inlined. `this` is `self`.
 * The skeleton update is FUN_004cfab0. func_808D0C14 is inlined: stand up is index 11 at -3. */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

static void func_808D0C14(EnFloormas* self) {
    FUN_00515538(&self->skelAnime, FLOORMAS_ANIM_STAND_UP, -3.0f);
    self->actionFunc = func_808D0C58;
}

void func_808D2D30(EnFloormas* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        func_808D0C14(self);
    }
}
}
