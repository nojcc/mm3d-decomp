/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * FUN_0052ff3c (mm's EnTrt_Blink). `this` is `self`.
 * MM3D's: the open-eye wait is 30, the half-closed frame waits 2, and the eye index test is >= 3. */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

void FUN_0052ff3c(EnTrt* self) {
    s16 decr = self->blinkTimer - 1;
    s16 eyeTexIndex;

    if (decr != 0) {
        self->blinkTimer = decr;
        return;
    }
    eyeTexIndex = self->eyeTexIndex + 1;
    if (eyeTexIndex >= 3) {
        self->eyeTexIndex = 0;
        self->blinkTimer = (s32)(Rand_ZeroOne() * 60.0f) + 30;
    } else {
        self->eyeTexIndex = eyeTexIndex;
        self->blinkTimer = 2;
    }
}
}
