/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Iceblock/z_obj_iceblock.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and func_80A23F90's
 * threshold, computed once before its loop as ObjSkateblock's copy (func_80A21548) does. */
#include "game/actors/Obj_Iceblock/z_obj_iceblock.h"

extern "C" {

s32 FUN_0048e104(ObjIceblock* self) {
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

#ifdef NON_MATCHING
// 5 words off: the game stores the height and the velocity before it sets the flag; this interleaves them.
s32 func_80A23F90(ObjIceblock* self, PlayState* play) {
    self->unk_1B0 &= ~4;

    if (func_80A23D08(self, play)) {
        f32 phi_f2 = BGCHECK_Y_MIN;
        s32 ret = false;
        f32 temp_f12 = self->dyna.actor.world.pos.y - 10.0f;
        s32 i;
        ObjIceBlockUnkStruct2* ptr;

        for (i = 0; i < ARRAY_COUNT(self->unk_1F4); i++) {
            ptr = &self->unk_1F4[i];
            if ((temp_f12 < ptr->unk_04) && (phi_f2 < ptr->unk_04)) {
                phi_f2 = ptr->unk_04;
                ret = true;
            }
        }

        if (ret) {
            self->dyna.actor.world.pos.y = phi_f2;
            self->unk_1B0 |= 4;
            self->dyna.actor.velocity.y = 0.0f;
        }
        return ret;
    }
    return false;
}
#endif
}
