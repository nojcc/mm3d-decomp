/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Scopenuts/z_en_scopenuts.c.
 * func_80BCB1C8, in its own unit so the statics in z_en_scopenuts.cpp stay inlined. `this` is `self`. */
#include "game/actors/En_Scopenuts/z_en_scopenuts.h"

extern "C" {

void func_80BCB1C8(EnScopenuts* self, PlayState* play) {
    self->unk_350 *= 0.92f;
    Actor_SetScale(&self->actor, self->unk_350);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        SET_WEEKEVENTREG(WEEKEVENTREG_52_40);
        Actor_Kill(&self->actor);
    }
}
}
