/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Fu_Kago/z_en_fu_kago.c.
 * EnFuKago_Update in its own unit. When unk_33C is 1 the action is stored directly; mm calls func_80AD0274,
 * which only does that store. `this` is `self`. */
#include "game/actors/En_Fu_Kago/z_en_fu_kago.h"

extern "C" {

void EnFuKago_Update(Actor* thisx, PlayState* play) {
    EnFuKago* self = (EnFuKago*)thisx;

    self->actionFunc(self, play);
    if (self->unk_33C == 1) {
        self->actionFunc = func_80AD0288;
    }
}
}
