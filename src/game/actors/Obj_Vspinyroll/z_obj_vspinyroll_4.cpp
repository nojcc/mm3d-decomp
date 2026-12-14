/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Vspinyroll/z_obj_vspinyroll.c.
 * FUN_003eb8bc, mm's func_80A3CFAC, in its own unit. Another game copy shares the code shape, so the name is FUN_.
 * `this` is `self`. */
#include "game/actors/Obj_Vspinyroll/z_obj_vspinyroll.h"

extern "C" {

void FUN_003eb8bc(ObjVspinyroll* self) {
    self->actionFunc = func_80A3CFE0;
    self->unk_3C2 = D_80A3D4DC[self->unk_398];
    self->dyna.actor.speed = 0.0f;
}
}
