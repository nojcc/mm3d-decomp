/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Iceblock/z_obj_iceblock.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Obj_Iceblock/z_obj_iceblock.h"

extern "C" {

s32 func_80A25238(ObjIceblock* self) {
    s16 phi_v0;

    if (fabsf(self->dyna.pushForce) > 0.1f) {
        if (self->dyna.pushForce > 0.0f) {
            phi_v0 = self->dyna.yRotation + 0x2000;
        } else {
            phi_v0 = self->dyna.yRotation - 0x6000;
        }
        if (phi_v0 < -0x4000) {
            return 3;
        }
        if (phi_v0 < 0) {
            return 1;
        }
        if (phi_v0 < 0x4000) {
            return 2;
        }
        return 0;
    }
    return -1;
}
}
