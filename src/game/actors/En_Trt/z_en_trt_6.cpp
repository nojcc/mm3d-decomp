/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * EnTrt_OpenThenCloseEyes, with EnTrt_CloseEyes and EnTrt_OpenEyes inlined. Function bodies as mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d. */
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
// 2 off, the game's length. The first compare loads the 40.0f constant before curFrame; armcc loads curFrame first.
void EnTrt_OpenThenCloseEyes(EnTrt* self) {
    if (self->skelAnime.curFrame >= 40.0f) {
        EnTrt_CloseEyes(self);
    } else if (self->skelAnime.curFrame >= 35.0f) {
        self->eyeTexIndex = 1;
    } else if (self->skelAnime.curFrame >= 10.0f) {
        EnTrt_OpenEyes(self);
    }
}
#endif
}
