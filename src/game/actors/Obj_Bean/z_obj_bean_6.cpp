/* armcc 5.04 b82. NON_MATCHING: see func_80937D54. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c.
 * func_80937D54, in its own unit so the one-caller statics in the other units stay inlined.
 * `this` is `self`. func_80937B54 is inlined.
 * MM3D's: the shake starts when the timer is 21, and both draws are FUN_00376320. */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

void func_80937C30(ObjBean* self);

static void func_80937B54(ObjBean* self) {
    Math_StepToS(&self->unk_1EE, self->unk_1F0, self->unk_1F2);
    Math_StepToS(&self->unk_1F4, self->unk_1F6, self->unk_1F8);
    self->unk_1FA += self->unk_1F4;
    self->unk_1FC = 6372.0f - (Math_SinS(self->unk_1FA) * self->unk_1EE);
    self->dyna.actor.scale.y = Math_SinS(self->unk_1FC) * 0.17434467f;
    self->dyna.actor.scale.x = self->dyna.actor.scale.z = Math_CosS(self->unk_1FC) * 0.12207746f;
}

#ifdef NON_MATCHING
// 5 off, same length. The 6372 subtraction holds the constant in s2 where the game holds it in s1.
void func_80937D54(ObjBean* self) {
    self->unk_1EC--;
    if (self->unk_1EC == 21) {
        self->unk_1F0 = FUN_00376320(200, 400);
        self->unk_1F6 = FUN_00376320(100, 500);
        self->unk_1F8 = 2000;
    }
    func_80937B54(self);
    if (self->unk_1EC < 0) {
        func_80937C30(self);
    }
}
#endif
}
