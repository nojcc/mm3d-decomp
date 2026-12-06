/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Am/z_en_am.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Am/z_en_am.h"

extern "C" {

void func_808B0508(EnAm* self, PlayState* play) {
    func_808B0208(self, play);
    if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        Math_StepToF(&self->actor.world.pos.x, self->actor.home.pos.x, 2.0f);
        Math_StepToF(&self->actor.world.pos.z, self->actor.home.pos.z, 2.0f);
    }
    if (self->actor.home.rot.y == self->actor.world.rot.y) {
        func_808AFF9C(self);
    }
}
}
