/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char01/z_dm_char01.c.
 * func_80AA90AC (0x2CB3E8), the action FUN_0033ef78 sets. Body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. */
#include "game/actors/Dm_Char01/z_dm_char01.h"

extern "C" {

void func_80AA90AC(DmChar01* self, PlayState* play) {
    Math_SmoothStepToF(&self->dyna.actor.world.pos.y, 0.0f, 0.05f, 2.0f, 0.001f);
}
}
