/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ani/z_en_ani.c.
 * EnAni_WaitForEyeOpen, in its own unit so the matched functions in z_en_ani.cpp stay as they are.
 * The blink delay is FUN_001f7488 of 10 and 10. */
#include "game/actors/En_Ani/z_en_ani.h"

extern "C" {

void EnAni_WaitForEyeOpen(EnAni* self) {
    if (self->blinkTimer > 0) {
        self->blinkTimer--;
    } else if (self->eyeState > 0) {
        self->eyeState--;
    } else {
        self->blinkFunc = EnAni_WaitForEyeClose;
        self->blinkTimer = FUN_001f7488(10, 10);
    }
}
}
