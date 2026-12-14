/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Goroiwa/z_en_goroiwa.c.
 * func_80941F10, in its own unit so the NON_MATCHING functions in z_en_goroiwa.cpp stay out of this compile.
 * `this` is `self`. */
#include "game/actors/En_Goroiwa/z_en_goroiwa.h"

extern "C" {

void func_80941F10(EnGoroiwa* self, PlayState* play) {
    if (!func_8094156C(self, play)) {
        if (self->unk_1C8 > 0) {
            self->unk_1C8--;
        } else {
            func_809419D0(self);
        }
    }
}
}
