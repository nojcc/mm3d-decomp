/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

void EnTrt_Goodbye(EnTrt* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (self->textId) {
            case 0x886:
                self->textId = 0x887;
                Message_ContinueTextbox(play, self->textId);
                break;

            case 0x887:
            case 0x88B:
                EnTrt_EndInteraction(play, self);
                break;

            default:
                break;
        }
    }
}

// MM3D's frame counts: 30 and 6 where mm has 20 and 3; it tests the eye index against 3, mm against 2.
void EnTrt_NodOff(EnTrt* self) {
    s16 decr = self->blinkTimer - 1;
    s16 eyeTexIndex;

    if (decr != 0) {
        self->blinkTimer = decr;
        return;
    }
    eyeTexIndex = self->eyeTexIndex + 1;
    if (eyeTexIndex >= 3) {
        self->eyeTexIndex = 1;
        self->blinkTimer = 30;
    } else {
        self->eyeTexIndex = eyeTexIndex;
        self->blinkTimer = 6;
    }
}
}
