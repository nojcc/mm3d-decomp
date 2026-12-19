/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zob/z_en_zob.c: func_80B9F86C, in its own unit (its callers in z_en_zob.cpp call it out
 * of line). Function body unchanged but for `this`, which is `self`, and MM3D's: SkelAnime_Update is FUN_004cfab0 and
 * EnZob_ChangeAnim takes mm's -5.0f morph frames as an argument. */
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

void func_80B9F86C(EnZob* self) {
    if (FUN_004cfab0(&self->skelAnime)) {
        switch (self->unk_304) {
            case 0:
                if (Rand_ZeroFloat(1.0f) > 0.7f) {
                    if (self->animIndex == ENZOB_ANIM_6) {
                        EnZob_ChangeAnim(self, ENZOB_ANIM_7, ANIMMODE_ONCE, -5.0f);
                    } else {
                        EnZob_ChangeAnim(self, ENZOB_ANIM_6, ANIMMODE_ONCE, -5.0f);
                    }
                } else {
                    EnZob_ChangeAnim(self, self->animIndex, ANIMMODE_ONCE, -5.0f);
                }
                break;

            case 1:
                EnZob_ChangeAnim(self, ENZOB_ANIM_3, ANIMMODE_LOOP, -5.0f);
                break;

            case 2:
                EnZob_ChangeAnim(self, ENZOB_ANIM_4, ANIMMODE_LOOP, -5.0f);
                break;

            case 3:
                EnZob_ChangeAnim(self, ENZOB_ANIM_5, ANIMMODE_LOOP, -5.0f);
                break;

            case 4:
                if (self->animIndex == ENZOB_ANIM_3) {
                    EnZob_ChangeAnim(self, ENZOB_ANIM_0, ANIMMODE_LOOP, -5.0f);
                } else {
                    EnZob_ChangeAnim(self, ENZOB_ANIM_3, ANIMMODE_ONCE, -5.0f);
                }
                break;

            case 5:
                if (Rand_ZeroFloat(1.0f) < 0.8f) {
                    EnZob_ChangeAnim(self, self->animIndex, ANIMMODE_ONCE, -5.0f);
                } else if (self->animIndex == ENZOB_ANIM_0) {
                    EnZob_ChangeAnim(self, ENZOB_ANIM_1, ANIMMODE_ONCE, -5.0f);
                } else {
                    EnZob_ChangeAnim(self, ENZOB_ANIM_0, ANIMMODE_ONCE, -5.0f);
                }
                break;

            default:
                break;
        }

        FUN_004cfab0(&self->skelAnime);
    }
}
}
