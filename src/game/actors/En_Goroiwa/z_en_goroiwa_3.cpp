/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Goroiwa/z_en_goroiwa.c.
 * func_809419D0 in its own unit, so the calls in the other units stay calls. func_8093EAB0 with 7 folds to one
 * or of the low three bits. `this` is `self`. */
#include "game/actors/En_Goroiwa/z_en_goroiwa.h"

extern "C" {

static void func_8093EAB0(EnGoroiwa* self, u8 arg0) {
    self->unk_1E5 &= ~7;
    self->unk_1E5 |= arg0;
}

void func_809419D0(EnGoroiwa* self) {
    self->actionFunc = func_80941A10;
    func_8093EAB0(self, 7);
    self->unk_1C4 = 1.0f;
}
}
