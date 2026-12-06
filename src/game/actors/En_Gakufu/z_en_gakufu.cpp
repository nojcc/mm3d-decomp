/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gakufu/z_en_gakufu.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Gakufu/z_en_gakufu.h"

extern "C" {

void EnGakufu_WaitForTimer(EnGakufu* self, PlayState* play) {
    if (self->actor.home.rot.x > 0) {
        EnGakufu_ProcessNotes(self);
        self->actionFunc = EnGakufu_DisplayOnTimer;
    }
}
}
