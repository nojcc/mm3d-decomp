/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c.
 * func_808BDEF8, in its own unit so the statics in z_en_dekunuts.cpp stay inlined.
 * `this` is `self`.
 * MM3D's: the skeleton update is FUN_004cfab0, and the run setup is inlined. unk_18D is 5.
 * The run animation is index 9 and unk_190 is 3, as the static in z_en_dekunuts.cpp. */
#include "game/actors/En_Dekunuts/z_en_dekunuts.h"

extern "C" {

void func_808BDEF8(EnDekunuts* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        self->unk_192 = BINANG_ROT180(self->actor.yawTowardsPlayer);
        self->unk_18D = 5;
        FUN_00512ba4(&self->skelAnime, DEKU_SCRUB_ANIM_RUN);
        self->unk_190 = 3;
        self->unk_18C = 0;
        self->collider.base.acFlags |= AC_ON;
        self->actionFunc = func_808BDFB8;
    }
    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0xE38);
}
}
