/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Mm3/z_en_mm3.c.
 * func_80A6F270, in its own unit so the inlined helper in z_en_mm3.cpp stays there. `this` is `self`.
 * The animation change is Actor_ChangeAnimationByInfo2, index 5. */
#include "game/actors/En_Mm3/z_en_mm3.h"

extern "C" {

void func_80A6F270(EnMm3* self) {
    self->unk_1DC = 1;
    self->unk_2B0 &= ~1;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnMm3AnimationInfo, ENMM3_ANIM_5);
    self->actionFunc = func_80A6F2C8;
}
}
