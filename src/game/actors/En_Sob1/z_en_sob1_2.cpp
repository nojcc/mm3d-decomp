/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sob1/z_en_sob1.c: EnSob1_StartShopping,
 * which MM3D calls out of line from EnSob1_LookToShopkeeperFromShelf (z_en_sob1.cpp), and EnSob1_Hello, which inlines
 * it. Bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnSob1_StartShopping
 * does not set the A button's action (mm's Interface_SetAButtonDoAction(play, DO_ACTION_DECIDE)), EnSob1_Hello's
 * advance test has no EnSob1_TestEndInteraction term, and CutsceneManager_Queue and CutsceneManager_IsNext take a
 * second argument (1 and 0). EnSob1_SetupAction is static because MM3D inlines it. */
#include "game/actors/En_Sob1/z_en_sob1.h"

extern "C" {

static void EnSob1_SetupAction(EnSob1* self, EnSob1ActionFunc action) {
    self->actionFunc = action;
}

void EnSob1_StartShopping(PlayState* play, EnSob1* self) {
    EnSob1_SetupAction(self, EnSob1_FaceShopkeeper);
    Message_ContinueTextbox(play, sFacingShopkeeperTextIds[self->shopType]);
    self->stickLeftPrompt.isEnabled = false;
    self->stickRightPrompt.isEnabled = true;
}

void EnSob1_Hello(EnSob1* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (self->cutsceneState == ENSOB1_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENSOB1_CUTSCENESTATE_PLAYING;
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
    if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->welcomeTextId == 0x68A) { // Welcome text when wearing Kafei's mask
            EnSob1_EndInteraction(play, self);
        } else {
            EnSob1_StartShopping(play, self);
        }
    }
}
}
