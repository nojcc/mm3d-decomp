/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dnp/z_en_dnp.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. */
#include "game/actors/En_Dnp/z_en_dnp.h"

extern "C" {

void func_80B3D2D4(EnDnp* self, PlayState* play) {
    if (self->unk_F0C & 0x20) {
        Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x3, 0x2AA8);
    } else {
        Math_ApproachS(&self->actor.shape.rot.y, self->actor.world.rot.y, 0x3, 0x2AA8);
    }
}
}
