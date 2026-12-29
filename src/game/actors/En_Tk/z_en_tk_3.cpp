/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tk/z_en_tk.c.
 * FUN_004eed10 is mm's func_80AED898; `this` is `self`. MM3D's: the frame test is FUN_004cfac0 with a step of 2/3
 * (0x4EED54); the end frame is read by SkelAnime_GetEndFrame, whose load armlink puts in place of the call (0x4EED48);
 * D_00686024 is mm's sAnimationSpeedInfo and FUN_004af728 mm's func_80AED940. */
#include "game/actors/En_Tk/z_en_tk.h"

extern "C" {

void FUN_004eed10(EnTk* self, PlayState* play) {
    self->unk_316 = 0;
    self->actor.speed = 0.0f;

    if (self->unk_2CA & 0x1000) {
        if ((self->animIndex == ENTK_ANIM_4) &&
            FUN_004cfac0(&self->skelAnime, SkelAnime_GetEndFrame(&self->skelAnime), 2.0f / 3)) {
            SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, ENTK_ANIM_7, &self->animIndex);
        }
    } else {
        SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, ENTK_ANIM_2, &self->animIndex);
    }

    self->actionFunc = FUN_004af728;
}
}
