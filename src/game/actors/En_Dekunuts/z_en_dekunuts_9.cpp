/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c.
 * func_808BDF60's out-of-line copy. The same body is static in z_en_dekunuts.cpp, where it is inlined.
 * The run animation is index 9 and unk_190 is 3. `this` is `self`. */
#include "game/actors/En_Dekunuts/z_en_dekunuts.h"

extern "C" {

void func_808BDF60(EnDekunuts* self) {
    FUN_00512ba4(&self->skelAnime, DEKU_SCRUB_ANIM_RUN);
    self->unk_190 = 3;
    self->unk_18C = 0;
    self->collider.base.acFlags |= AC_ON;
    self->actionFunc = func_808BDFB8;
}
}
