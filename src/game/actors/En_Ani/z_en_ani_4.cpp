/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ani/z_en_ani.c.
 * EnAni_WaitForEyeClose, in its own unit so the matched blink in z_en_ani_3.cpp stays as it is.
 * The eye opens until 2, then the blink returns to EnAni_WaitForEyeOpen. The delay is FUN_001f7488 of 20 and 20. */
#include "game/actors/En_Ani/z_en_ani.h"

extern "C" {

void EnAni_WaitForEyeClose(EnAni* self) {
    if (self->blinkTimer > 0) {
        self->blinkTimer--;
    } else if (self->eyeState < 2) {
        self->eyeState++;
    } else {
        self->blinkFunc = EnAni_WaitForEyeOpen;
        self->blinkTimer = FUN_001f7488(20, 20);
    }
}
}
