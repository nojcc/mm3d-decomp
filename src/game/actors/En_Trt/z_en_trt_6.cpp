/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * EnTrt_OpenThenCloseEyes, with EnTrt_CloseEyes and EnTrt_OpenEyes inlined; FUN_0026b174 (mm's EnTrt_EyesClosed),
 * and FUN_0026b0e8 (mm's EnTrt_OpenEyes2) with EnTrt_OpenEyes inlined. Function bodies as mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d. EnTrt_OpenEyesThenSetToBlink, with EnTrt_OpenEyes inlined, has a
 * blink function that is FUN_0052ff3c (mm's EnTrt_Blink). */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

static void EnTrt_CloseEyes(EnTrt* self) {
    if (self->eyeTexIndex >= 2) {
        self->eyeTexIndex = 2;
    } else {
        self->eyeTexIndex++;
    }
}

static void EnTrt_OpenEyes(EnTrt* self) {
    if (self->eyeTexIndex <= 0) {
        self->eyeTexIndex = 0;
    } else {
        self->eyeTexIndex--;
    }
}

#ifdef NON_MATCHING
// 2 words off. It matches with the frame held in a local that mm does not have, which is steering (CONTRIBUTING
// section 6).
void EnTrt_OpenThenCloseEyes(EnTrt* self) {
    if (self->skelAnime.unk_3C.curFrame >= 40.0f) {
        EnTrt_CloseEyes(self);
    } else if (self->skelAnime.unk_3C.curFrame >= 35.0f) {
        self->eyeTexIndex = 1;
    } else if (self->skelAnime.unk_3C.curFrame >= 10.0f) {
        EnTrt_OpenEyes(self);
    }
}
#endif

void FUN_0026b174(EnTrt* self) {
    self->eyeTexIndex = 2;
}

void FUN_0026b0e8(EnTrt* self) {
    EnTrt_OpenEyes(self);
}

#ifdef NON_MATCHING
// 2 words off. It matches with the frame held in a local that mm does not have, which is steering (CONTRIBUTING
// section 6).
void EnTrt_OpenEyesThenSetToBlink(EnTrt* self) {
    if (self->skelAnime.unk_3C.curFrame >= 7.0f) {
        EnTrt_OpenEyes(self);
        if (self->eyeTexIndex == 0) {
            self->blinkFunc = FUN_0052ff3c;
        }
    }
}
#endif
}
