/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt2/z_en_trt2.c.
 * FUN_00548908, mm's func_80AD4608, the blink timer. The short blink is 2 frames and the random wait adds 30
 * (mm's 1 and 20, scaled by 3 / 2). `this` is `self`. */
#include "game/actors/En_Trt2/z_en_trt2.h"

extern "C" {

void FUN_00548908(EnTrt2* self) {
    s16 temp = self->unk_3B6 - 1;

    if (temp != 0) {
        self->unk_3B6 = temp;
        return;
    }

    temp = self->unk_3B8 + 1;
    if (temp >= 3) {
        self->unk_3B8 = 0;
        self->unk_3B6 = (s32)(Rand_ZeroOne() * 60.0f) + 30;
    } else {
        self->unk_3B8 = temp;
        self->unk_3B6 = 2;
    }
}
}
