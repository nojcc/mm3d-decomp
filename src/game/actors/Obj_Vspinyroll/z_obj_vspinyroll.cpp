/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Vspinyroll/z_obj_vspinyroll.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d; func_80A3C560 and
 * func_80A3C658 are static because MM3D inlines them. */
#include "game/actors/Obj_Vspinyroll/z_obj_vspinyroll.h"

extern "C" {

static void func_80A3C560(ObjVspinyroll* self) {
    f32 magnitude;
    Vec3f* sp20 = &self->unk_39C[self->unk_398 ^ 1];

    Math_Vec3f_Diff(sp20, &self->dyna.actor.world.pos, &self->unk_3B4);
    magnitude = Math3D_Vec3fMagnitude(&self->unk_3B4);
    if (magnitude < 0.01f) {
        Math_Vec3f_Diff(sp20, &self->unk_39C[self->unk_398], &self->unk_3B4);
        magnitude = Math3D_Vec3fMagnitude(&self->unk_3B4);
        if (magnitude < 0.01f) {
            Math_Vec3f_Copy(&self->unk_3B4, &gZeroVec3f);
            return;
        }
    }
    Math_Vec3f_Scale(&self->unk_3B4, 1.0f / magnitude);
}

static void func_80A3C658(ObjVspinyroll* self) {
    self->dyna.actor.world.rot.y = Math_Vec3f_Yaw(&self->dyna.actor.world.pos, &self->unk_39C[self->unk_398 ^ 1]);
}

void func_80A3C6CC(ObjVspinyroll* self) {
    self->unk_398 ^= 1;
    func_80A3C658(self);
    func_80A3C560(self);
}
}
