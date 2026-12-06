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
}
