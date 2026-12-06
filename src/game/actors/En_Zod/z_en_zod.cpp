/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zod/z_en_zod.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Zod/z_en_zod.h"

extern "C" {

void func_80BAFADC(EnZod* self, PlayState* play) {
    u8 talkState;

    EnZod_UpdateAnimation(self);
    talkState = Message_GetState(&play->msgCtx);
    if (talkState != TEXT_STATE_CLOSING) {
        if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
            Message_CloseTextbox(play);
            self->actionFunc = func_80BAFB84;
            EnZod_ChangeAnim(self, ENZOD_ANIM_PLAYING_LENTO, ANIMMODE_ONCE);
        }
    } else {
        self->actionFunc = func_80BAFB84;
        EnZod_ChangeAnim(self, ENZOD_ANIM_PLAYING_LENTO, ANIMMODE_ONCE);
    }
}
}
