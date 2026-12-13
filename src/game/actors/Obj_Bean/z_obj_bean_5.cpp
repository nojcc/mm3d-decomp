/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c. In its own unit: z_obj_bean.cpp has statics.
 * func_80937B54 and func_80937CE4 are static: MM3D inlines both into func_80937CA0. The wait is
 * FUN_001f7488 (mm's Rand_S16Offset, frame-scaled); the two angle draws stay FUN_00376320. */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

static void func_80937B54(ObjBean* self) {
    Math_StepToS(&self->unk_1EE, self->unk_1F0, self->unk_1F2);
    Math_StepToS(&self->unk_1F4, self->unk_1F6, self->unk_1F8);
    self->unk_1FA += self->unk_1F4;
    self->unk_1FC = 6372.0f - (Math_SinS(self->unk_1FA) * self->unk_1EE);
    self->dyna.actor.scale.y = Math_SinS(self->unk_1FC) * 0.17434467f;
    self->dyna.actor.scale.x = self->dyna.actor.scale.z = Math_CosS(self->unk_1FC) * 0.12207746f;
}

static void func_80937CE4(ObjBean* self) {
    self->unk_1E8 = func_80937D54;
    self->unk_1EC = FUN_001f7488(30, 4);
    self->unk_1F0 = FUN_00376320(2000, 1000);
    self->unk_1F2 = 200;
    self->unk_1F6 = FUN_00376320(14000, 6000);
    self->unk_1F8 = 4000;
}

void func_80937CA0(ObjBean* self) {
    self->unk_1EC--;
    func_80937B54(self);
    if (self->unk_1EC < 0) {
        func_80937CE4(self);
    }
}
}
