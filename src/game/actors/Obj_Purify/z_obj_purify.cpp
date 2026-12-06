/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Purify/z_obj_purify.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the 70.0f MM3D lowers the
 * cursed part by (90.0f in mm); func_80A8515C is static here because MM3D inlines it. */
#include "game/actors/Obj_Purify/z_obj_purify.h"

extern "C" {

static void func_80A8515C(ObjPurify* self) {
    self->dyna.actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->dyna.actor.draw = func_80A851C8;
    self->gfxIndex = 1;
    self->actionFunc = ObjPurify_DoNothing;
}

void func_80A850E8(ObjPurify* self, PlayState* play) {
    Math_StepToF(&self->unk168[0], self->dyna.actor.home.pos.y - 70.0f, 0.9f);
    if (Math_StepToF(&self->unk168[1], self->dyna.actor.home.pos.y, 0.9f)) {
        func_80A8515C(self);
    }
}
}
