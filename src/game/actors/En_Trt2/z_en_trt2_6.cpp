/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt2/z_en_trt2.c.
 * func_80AD3B6C, in its own unit so the matched functions in the other Kotake units are left alone.
 * `this` is `self`. The wait is 10 frames scaled by 3/2. */
#include "game/actors/En_Trt2/z_en_trt2.h"

extern "C" {

void func_80AD3B6C(EnTrt2* self, PlayState* play) {
    if (DECR(self->unk_3B0) == 0) {
        self->unk_3B0 = 10 * 3 / 2;
        self->actor.velocity.y = -1.0f;
        EnTrt2_ChangeAnim(&self->skelAnime, sEnTrt2AnimationInfo, TRT2_ANIM_FLY_DOWN);
        self->unk_FF2 = 8;
    }
}
}
