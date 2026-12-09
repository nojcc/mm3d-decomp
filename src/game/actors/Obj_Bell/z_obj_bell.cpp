/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bell/z_obj_bell.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 */
#include "game/actors/Obj_Bell/z_obj_bell.h"

extern "C" {

s32 func_80A35510(ObjBell* self, s32 arg1) {
    Vec3f bumperPos;
    Vec3f worldPos;
    s32 phi_a3 = false;

    if (((arg1 == 0) && (self->unk_21C < 1000.0f)) || ((arg1 == 1) && (self->unk_21C < 4000.0f)) || (arg1 == 2)) {
        phi_a3 = true;
    }

    switch (arg1) {
        case 0:
            self->unk_21C += ((self->unk_21C > 1000.0f) ? 250.0f : 1000.0f);
            break;

        case 1:
            self->unk_21C += ((self->unk_21C > 3000.0f) ? 750.0f : 3000.0f);
            break;

        case 2:
            self->unk_21C += 9000.0f;
            break;
    }

    self->unk_21C = CLAMP(self->unk_21C, 0.0f, 18000.0f);
    if (phi_a3 == true) {
        Math_Vec3s_ToVec3f(&bumperPos, &self->collider2.elem.acDmgInfo.hitPos);
        Math_Vec3f_Copy(&worldPos, &self->dyna.actor.world.pos);
        self->dyna.actor.world.rot.y = Math_Vec3f_Yaw(&bumperPos, &worldPos);
        if (self->unk_20C <= 0x4000 && self->unk_20C >= -0x4000) {
            self->unk_20C -= 0x4000;
        } else {
            self->unk_20C += 0x4000;
        }
    }
    return phi_a3;
}

} // extern "C"
