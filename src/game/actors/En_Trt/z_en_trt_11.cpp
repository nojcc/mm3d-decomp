/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * EnTrt_EndInteraction, in its own unit so its callers keep calling it. `this` is `self`.
 * MM3D's: the message closes with FUN_001d17fc(MessageMgr_Get()->window, 1) (mm sets msgMode and stateTimer), the
 * timer is 120 and the sleep sound timer 15 (mm's 80 and 10, 30 frames a second). */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

void EnTrt_EndInteraction(PlayState* play, EnTrt* self) {
    Player* player = GET_PLAYER(play);

    if (self->cutsceneState == ENTRT_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        self->cutsceneState = ENTRT_CUTSCENESTATE_STOPPED;
    }
    Actor_TalkOfferAccepted(&self->actor, &play->state);
    FUN_001d17fc(MessageMgr_Get()->window, 1);
    Interface_SetHudVisibility(HUD_VISIBILITY_ALL);
    self->drawCursor = 0;
    self->stickLeftPrompt.isEnabled = false;
    self->stickRightPrompt.isEnabled = false;
    player->stateFlags2 &= ~PLAYER_STATE2_20000000;
    play->interfaceCtx.bButtonInterfaceDoActionActive = false;
    play->interfaceCtx.bButtonInterfaceDoAction = 0;
    self->textId = 0x834;
    self->timer = 120;
    self->flags |= ENTRT_FULLY_AWAKE;
    self->sleepSoundTimer = 15;
    self->actor.textId = 0;
    self->actionFunc = EnTrt_IdleSleeping;
    self->blinkFunc = EnTrt_NodOff;
}
}
