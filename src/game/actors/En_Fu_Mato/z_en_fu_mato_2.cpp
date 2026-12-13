/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Fu_Mato/z_en_fu_mato.c. In its own unit: z_en_fu_mato.cpp has a static.
 * The target's speed is 2.0f * 2.0f / 3.0f (mm's 2.0f), scaled for 30 fps. */
#include "game/actors/En_Fu_Mato/z_en_fu_mato.h"

extern "C" {

void func_80ACE51C(EnFuMato* self, PlayState* play) {
    EnFu* fu = (EnFu*)self->dyna.actor.parent;
    Vec3f target;
    f32 dist;

    target.x = self->unk_3D4[self->unk_3CC].x;
    target.y = self->unk_3D4[self->unk_3CC].y;
    target.z = self->unk_3D4[self->unk_3CC].z;

    dist = Math_Vec3f_DistXZ(&self->dyna.actor.world.pos, &target);
    self->dyna.actor.world.rot.y = Math_Vec3f_Yaw(&self->dyna.actor.world.pos, &target);
    self->dyna.actor.world.rot.x = Math_Vec3f_Pitch(&self->dyna.actor.world.pos, &target);

    if (dist < 10.0f) {
        if (self->unk_3CC < (self->unk_3D0 - 1)) {
            self->unk_3CC++;
        } else {
            self->unk_3CC = 0;
        }
    }

    self->dyna.actor.speed = 2.0f * 2.0f / 3.0f;
    self->dyna.actor.shape.rot.y = Math_Vec3f_Yaw(&self->dyna.actor.world.pos, &self->dyna.actor.parent->world.pos);
    Actor_MoveWithGravity(&self->dyna.actor);

    if (fu->unk_106E != 0) {
        func_80ACE4B4(self);
    }
}
}
