/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Vspinyroll/z_obj_vspinyroll.c.
 * FUN_0058345c (mm's func_80A3CEE0) in its own unit. The step is 0x6E at 30 frames a second, which is
 * 0x49. Named FUN_ because another function has the same shape. `this` is `self`. */
#include "game/actors/Obj_Vspinyroll/z_obj_vspinyroll.h"

extern "C" {

void FUN_0058345c(ObjVspinyroll* self, PlayState* play) {
    self->unk_3C0 += (s16)(s32)(0x6E * 2.0f / 3.0f + 0.5f);
    if (self->unk_3C0 > 0xFA0) {
        self->unk_3C0 = 0xFA0;
    }
}
}
