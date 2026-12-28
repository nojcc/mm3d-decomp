/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wf/z_en_wf.c.
 * FUN_002f7d0c is mm's func_809922B4 (its shape is shared), with SkelAnime_Update as FUN_004cfab0. It is apart from
 * func_80991438 and func_80992A74 (z_en_wf.cpp) and FUN_0030b5d0 (mm's func_80991200, z_en_wf_2.cpp), which MM3D
 * calls out of line here. `this` is `self`. */
#include "game/actors/En_Wf/z_en_wf.h"

extern "C" {

void FUN_002f7d0c(EnWf* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (!Actor_OtherIsTargeted(play, &self->actor) && (self->actor.xzDistToPlayer < 170.0f) &&
            (self->actor.xzDistToPlayer > 140.0f) && (Rand_ZeroOne() < 0.2f)) {
            func_80991438(self);
        } else if ((play->gameplayFrames % 2) != 0) {
            func_80992A74(self, play);
        } else {
            FUN_0030b5d0(self);
        }
    }
    if (self->unk_2A2 == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_WOLFOS_CRY);
    }
}
}
