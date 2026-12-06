/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ossan/z_en_ossan.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Ossan/z_en_ossan.h"

extern "C" {

void EnOssan_WaitForBlink(EnOssan* self) {
    s16 decr = self->blinkTimer - 1;

    if (decr != 0) {
        self->blinkTimer = decr;
    } else {
        self->blinkFunc = EnOssan_Blink;
    }
}

void EnOssan_CannotBuy(EnOssan* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->actionFunc = self->prevActionFunc;
        Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
    }
}
}
