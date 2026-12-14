/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Okarina_Effect/z_en_okarina_effect.c.
 * func_8096B174. `this` is `self`. MM3D does not test pauseCtx.state. gameOverCtx.state is
 * play->gameOverState, and msgCtx.msgLength is the message window's word at +0x3DC.
 * EnOkarinaEffect_SetupAction is inlined: the action is stored directly. */
#include "game/actors/En_Okarina_Effect/z_en_okarina_effect.h"

extern "C" {

#define GAMEOVER_INACTIVE 0

void func_8096B174(EnOkarinaEffect* self, PlayState* play) {
    DECR(self->timer);

    if ((play->gameOverState == GAMEOVER_INACTIVE) && (MessageMgr_Get()->window->msgLength == 0) &&
        !FrameAdvance_IsEnabled(play) && (self->timer == 0)) {
        self->actionFunc = func_8096B1FC;
    }
}
}
