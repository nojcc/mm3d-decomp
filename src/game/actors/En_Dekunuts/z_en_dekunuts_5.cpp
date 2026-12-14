/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c.
 * func_808BD428. Its own unit: z_en_dekunuts.cpp has statics inlined into matched functions. `this` is `self`.
 * The up animation is index 6, played at speed 0 through FUN_00516e28. The collider height is the float 5.0f. */
#include "game/actors/En_Dekunuts/z_en_dekunuts.h"

extern "C" {

void func_808BD428(EnDekunuts* self) {
    FUN_00516e28(&self->skelAnime, DEKU_SCRUB_ANIM_UP, 0.0f);
    self->unk_190 = FUN_001f7488(100, 50);
    self->collider.dim.height = 5.0f;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    self->collider.base.acFlags &= ~AC_ON;
    self->actionFunc = func_808BD49C;
}
}
