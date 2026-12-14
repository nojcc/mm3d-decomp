/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Spinyroll/z_obj_spinyroll.c.
 * func_80A1EAE0, in its own unit so the matched functions in z_obj_spinyroll.cpp stay as they are.
 * `this` is `self`. A finished step stores the next action instead of calling the setup. */
#include "game/actors/Obj_Spinyroll/z_obj_spinyroll.h"

extern "C" {

void func_80A1EAE0(ObjSpinyroll* self, PlayState* play) {
    if (Math_ScaledStepToS(&self->unk_4DA, self->unk_4DC, 0x6E)) {
        if (!self->unk_49C) {
            self->actionFunc = FUN_0058f5f0;
        } else {
            self->actionFunc = FUN_0028867c;
        }
    }
}
}
