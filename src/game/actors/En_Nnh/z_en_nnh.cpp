/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Nnh/z_en_nnh.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Nnh/z_en_nnh.h"

extern "C" {

void EnNnh_Dialogue(EnNnh* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        EnNnh_SetupWaitForDialogue(self);
    }
}
}
