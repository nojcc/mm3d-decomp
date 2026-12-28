/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char00/z_dm_char00.c.
 * func_80AA695C (0x382270). Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D's
 * animIndex is at 0x565. */
#include "game/actors/Dm_Char00/z_dm_char00.h"

extern "C" {

void func_80AA695C(DmChar00* self, PlayState* play) {
    if (self->animIndex == DMCHAR00_ANIM_44) {
        Math_SmoothStepToF(&self->actor.world.pos.x, 0.0f, 0.5f, 0.5f, 0.001f);
        Math_SmoothStepToF(&self->actor.world.pos.y, 30.0f, 0.5f, 0.5f, 0.001f);
        Math_SmoothStepToF(&self->actor.world.pos.z, -680.0f, 0.5f, 10.0f, 0.001f);
    }
}
}
