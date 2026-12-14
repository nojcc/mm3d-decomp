/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c.
 * func_808BD870, in its own unit so the statics in z_en_dekunuts.cpp stay inlined. `this` is `self`.
 * The idle animation is index 8. Coming from the spit sets unk_190 to 0x1003 (mm's 4098). */
#include "game/actors/En_Dekunuts/z_en_dekunuts.h"

extern "C" {

void func_808BD870(EnDekunuts* self) {
    Animation_MorphToLoop(&self->skelAnime, DEKU_SCRUB_ANIM_IDLE, -3.0f);
    if (self->actionFunc == func_808BDA4C) {
        self->unk_190 = 0x1003;
    } else {
        self->unk_190 = 1;
    }
    self->actionFunc = func_808BD8D8;
}
}
