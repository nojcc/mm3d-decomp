/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Okarina_Effect/z_en_okarina_effect.c.
 * func_8096B174. `this` is `self`. MM3D does not test pauseCtx.state. gameOverCtx.state is
 * play->gameOverState, and msgCtx.msgLength is the message window's word at +0x3DC.
 * EnOkarinaEffect_SetupAction is inlined: the action is stored directly.
 * func_8096B104: MM3D's timer is 120 (mm's 80), unk_883E 30 (mm's precipitation 60) and the delay 751.0f (mm's 501.0f);
 * FUN_001aef64 stands where mm has Environment_PlayStormNatureAmbience. It also keeps the weather FUN_001b8398 returns
 * and sets 1 (0x24C3AC to 0x24C3C4). */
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

void func_8096B104(EnOkarinaEffect* self, PlayState* play) {
    self->timer = 120;
    play->unk_883E = 30;
    D_0079C6E0.delayTimer = 751.0f;
    play->lightningState = 2;
    FUN_001aef64(play);
    self->actionFunc = func_8096B174;
    self->unk_1FA = FUN_001b8398();
    if (self->unk_1FA != 1) {
        FUN_0017e63c(1);
    }
}
}
