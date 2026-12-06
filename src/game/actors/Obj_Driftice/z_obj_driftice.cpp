/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Driftice/z_obj_driftice.c. Function bodies unchanged but for `this`, which is `self` in
 * C++ as in zeldaret/oot3d. */
#include "game/actors/Obj_Driftice/z_obj_driftice.h"

extern "C" {

void func_80A674C4(ObjDriftice* self, PlayState* play) {
    self->unk_2FC--;
    if (self->unk_2FC <= 0) {
        self->dyna.actor.speed = 0.0f;
        func_80A671CC(self);
    }
}
}
