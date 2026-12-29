/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bomjima/z_en_bomjima.c.
 * func_80BFEB1C, in its own unit so the statics in z_en_bomjima.cpp stay inlined. `this` is `self`.
 * func_80BFE65C is inlined. The hands-on-hips animation is index 1. */
#include "game/actors/En_Bomjima/z_en_bomjima.h"

extern "C" {

void func_80BFEB1C(EnBomjima* self) {
    EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_HANDS_ON_HIPS, 1.0f);
    func_80BFE65C(self);
    self->action = 0;
    self->actionFunc = func_80BFEB64;
}
}
