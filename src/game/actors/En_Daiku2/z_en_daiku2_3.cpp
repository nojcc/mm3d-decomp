/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Daiku2/z_en_daiku2.c:
 * func_80BE71D8. A unit of its own: it calls func_80BE64C0 out of line, and that function is defined in
 * z_en_daiku2.cpp. MM3D tests the end frame once, through FUN_0022dc60(skel, animEndFrame, 2/3), then switches
 * on the animation (mm tests curFrame >= animEndFrame in each branch). */
#include "game/actors/En_Daiku2/z_en_daiku2.h"

extern "C" {

void func_80BE71D8(EnDaiku2* self, PlayState* play) {
    if (func_80BE64C0(self, play)) {
        func_80BE6CFC(self);
    } else if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        if (self->animIndex == ENDAIKU2_ANIM_9) {
            EnDaiku2_ChangeAnim(self, ENDAIKU2_ANIM_0);
        } else if (self->animIndex == ENDAIKU2_ANIM_0) {
            EnDaiku2_ChangeAnim(self, ENDAIKU2_ANIM_5);
        } else if (self->animIndex == ENDAIKU2_ANIM_5) {
            func_80BE65B4(self, play);
        }
    }
}
}
