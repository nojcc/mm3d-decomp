/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ossan/z_en_ossan.c. EnOssan_EndInteraction, in its own unit. `this` is `self`. MM3D
 * closes the message window with FUN_001d17fc and clears the player's state flag through stateFlags2. */
#include "game/actors/En_Ossan/z_en_ossan.h"

extern "C" {

void EnOssan_EndInteraction(PlayState* play2, EnOssan* self) {
    PlayState* play = play2;
    Player* player = GET_PLAYER(play);

    Actor_TalkOfferAccepted(&self->actor, &play->state);
    FUN_001d17fc(MessageMgr_Get()->window, 1);
    Interface_SetHudVisibility(50);
    self->drawCursor = 0;
    self->stickLeftPrompt.isEnabled = false;
    self->stickRightPrompt.isEnabled = false;
    player->stateFlags2 &= ~PLAYER_STATE2_20000000;
    play->interfaceCtx.bButtonInterfaceDoActionActive = false;
    play->interfaceCtx.bButtonInterfaceDoAction = 0;
    if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        self->cutsceneState = ENOSSAN_CUTSCENESTATE_STOPPED;
    }
    self->actionFunc = (self->actor.params == ENOSSAN_CURIOSITY_SHOP_MAN) ? EnOssan_BeginInteraction : EnOssan_Idle;
}
}
