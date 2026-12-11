/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c:
 * EnTrt_CannotBuy. Its own file and its own static EnTrt_GetItemTextId, so z_en_trt.cpp's copy stays inlined
 * there. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. It also advances on
 * TEXT_STATE_DONE (mm: TEXT_STATE_EVENT only). When the restored action is EnTrt_FaceShopkeeper it calls
 * EnTrt_StartShopping instead of continuing the text. */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

static u16 EnTrt_GetItemTextId(EnTrt* self) {
    EnGirlA* item = self->items[self->cursorIndex];

    if ((item->actor.params == SI_POTION_BLUE) && !(self->flags & ENTRT_GIVEN_MUSHROOM)) {
        return 0x880;
    }
    return item->actor.textId;
}

void EnTrt_CannotBuy(EnTrt* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (((talkState == TEXT_STATE_EVENT) || (talkState == TEXT_STATE_DONE)) && Message_ShouldAdvance(play)) {
        self->actionFunc = self->prevActionFunc;
        if (self->actionFunc == EnTrt_FaceShopkeeper) {
            EnTrt_StartShopping(play, self);
        } else {
            Message_ContinueTextbox(play, EnTrt_GetItemTextId(self));
        }
    }
}
}
