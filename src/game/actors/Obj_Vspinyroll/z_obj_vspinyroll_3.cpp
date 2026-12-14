/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Vspinyroll/z_obj_vspinyroll.c.
 * func_80A3CFE0 in its own unit. Reaching the angle stores the action directly; mm calls func_80A3D024,
 * which only does that store. `this` is `self`. */
#include "game/actors/Obj_Vspinyroll/z_obj_vspinyroll.h"

extern "C" {

void func_80A3CFE0(ObjVspinyroll* self, PlayState* play) {
    if (Math_ScaledStepToS(&self->unk_3C0, self->unk_3C2, 0x6E)) {
        self->actionFunc = func_80A3D038;
    }
}
}
