/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Daiku/z_en_daiku.c: func_80943BDC,
 * which calls func_80943820 (z_en_daiku.cpp) out of line, where armcc would inline it in one unit. Body as mm's but
 * for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's end-of-animation test: mm's
 * curFrame >= animEndFrame is FUN_0022dc60(skel, animEndFrame, 2/3) (so mm's curFrame local is gone). */
#include "game/actors/En_Daiku/z_en_daiku.h"

extern "C" {

void func_80943BDC(EnDaiku* self, PlayState* play) {
    if ((self->unk_278 == ENDAIKU_PARAM_FF_2) && FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        if (Rand_ZeroOne() < 0.5f) {
            EnDaiku_ChangeAnim(self, ENDAIKU_ANIM_7);
        } else {
            EnDaiku_ChangeAnim(self, ENDAIKU_ANIM_8);
        }
    }

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        func_80943820(self);
    }
}
}
