/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * EnTrt_EndConversation. Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

void EnTrt_EndConversation(EnTrt* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (talkState == TEXT_STATE_EVENT) {
        if (Message_ShouldAdvance(play)) {
            EnTrt_EndInteraction(play, self);
        }
    } else if (talkState == TEXT_STATE_DONE) {
        if (Message_ShouldAdvance(play)) {
            EnTrt_EndInteraction(play, self);
        }
    }
}
}
