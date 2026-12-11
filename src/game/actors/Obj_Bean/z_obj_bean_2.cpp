/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c:
 * func_80936F24, which func_80938958 calls out of line where armcc would inline it in z_obj_bean.cpp. Body as mm's but
 * for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's angle steps 0x79, 0xA7 and 0x43 (mm's 0xB6, 0xFB
 * and 0x64, scaled for 30 frames a second). */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

void func_80936F24(ObjBean* self) {
    self->unk_1AC += 0x79;
    self->unk_1AE += 0xA7;
    self->unk_1B0 += 0x43;
    Math_StepToF(&self->unk_1C8, 2.0f, 0.1f);
    self->unk_1CC = (Math_SinS(self->unk_1AC * 3) + Math_SinS(self->unk_1AE * 3)) * self->unk_1C8;
    self->unk_1D0 = (Math_CosS(self->unk_1AC * 4) + Math_CosS(self->unk_1AE * 4)) * self->unk_1C8;
    self->dyna.actor.scale.z =
        ((Math_SinS(self->unk_1B0 * 5) * 0.06f) + (Math_SinS(self->unk_1AE * 8) * 0.01f) + 1.07f) * 0.1f;
    self->dyna.actor.scale.x = self->dyna.actor.scale.z;
    self->dyna.actor.scale.y = ((Math_CosS(self->unk_1B0 * 10) * 0.2f) + 1.0f) * 0.1f;
    self->dyna.actor.shape.rot.y = (self->dyna.actor.home.rot.y + (s32)(Math_SinS(self->unk_1AC * 3) * 1000.0f)) +
                                   (s32)(Math_SinS(self->unk_1B0 * 2) * 2100.0f);
}
}
