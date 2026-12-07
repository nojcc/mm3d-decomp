/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kusa2/z_en_kusa2.c. Function body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's timer of 120 where mm's is 80. */
#include "game/actors/En_Kusa2/z_en_kusa2.h"

extern "C" {

void func_80A5DC70(EnKusa2* self) {
    self->actionFunc = func_80A5DC98;
    self->actor.draw = func_80A5EA48;
    self->unk_28A = 120;
}
void func_80A5C718(EnKusa2UnkBssSubStruct* arg0) {
    Math_ScaledStepToS(&arg0->unk_20, arg0->unk_22, 0x4B0);

    if ((arg0->unk_1C > 0.0f) && (Rand_ZeroOne() < 0.05f)) {
        arg0->unk_1C = -arg0->unk_1C;
    }

    arg0->unk_0C.x = Math_SinS(arg0->unk_22) * arg0->unk_18;
    arg0->unk_0C.y += arg0->unk_1C;
    arg0->unk_0C.z = Math_CosS(arg0->unk_22) * arg0->unk_18;

    arg0->unk_00.x += arg0->unk_0C.x;
    arg0->unk_00.y += arg0->unk_0C.y;
    arg0->unk_00.z += arg0->unk_0C.z;
}
}
