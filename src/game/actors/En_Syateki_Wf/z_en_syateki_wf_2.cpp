/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Wf/z_en_syateki_wf.c:
 * EnSyatekiWf_Howl and EnSyatekiWf_Land, which call EnSyatekiWf_SetupRun out of line where
 * z_en_syateki_wf.cpp's EnSyatekiWf_WaitToMove inlines it. Bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's FUN_004cfac0 (Animation_OnFrame with its 2/3 step) where mm calls Animation_OnFrame. */
#include "game/actors/En_Syateki_Wf/z_en_syateki_wf.h"

extern "C" {

void EnSyatekiWf_Howl(EnSyatekiWf* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        self->timer--;
        if (self->timer == 0) {
            EnSyatekiWf_SetupRun(self);
        }
    }
}

void EnSyatekiWf_Land(EnSyatekiWf* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        EnSyatekiWf_SetupRun(self);
    }
}
}
