/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bsb/z_en_bsb.c.
 * func_80C0C86C, in its own unit so the static in z_en_bsb.cpp stays inlined.
 * `this` is `self`.
 * MM3D's: the speed is stored first, the morph is -2, the wait is FUN_001f7488(0, 30), and
 * unk_02DC is the word 1. */
#include "game/actors/En_Bsb/z_en_bsb.h"

#define WEEKEVENTREG_85_40 PACK_WEEKEVENTREG_FLAG(85, 0x40)

extern "C" {

void func_80C0C86C(EnBsb* self) {
    self->actor.speed = 2.0f;
    self->unk_02A4 = 0;
    self->unk_02DC = 1;
    EnBsb_ChangeAnim(self, ENBSB_ANIM_4, -2.0f);
    self->unk_0294 = FUN_001f7488(0, 30);
    SET_WEEKEVENTREG(WEEKEVENTREG_85_40);
    self->unk_02B4 = 4;
    self->actionFunc = func_80C0C8EC;
}
}
