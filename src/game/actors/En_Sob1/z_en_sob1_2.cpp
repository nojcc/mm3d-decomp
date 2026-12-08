/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sob1/z_en_sob1.c: EnSob1_StartShopping,
 * which MM3D calls out of line from EnSob1_LookToShopkeeperFromShelf (z_en_sob1.cpp), and EnSob1_Hello, which inlines
 * it. Bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnSob1_StartShopping
 * does not set the A button's action (mm's Interface_SetAButtonDoAction(play, DO_ACTION_DECIDE)), EnSob1_Hello's
 * advance test has no EnSob1_TestEndInteraction term, and CutsceneManager_Queue and CutsceneManager_IsNext take a
 * second argument (1 and 0). EnSob1_SetupAction is static because MM3D inlines it.
 * EnSob1_SetupStartShopping and EnSob1_Idle: MM3D's SetupStartShopping does not set the A button's action (mm's
 * Interface_SetAButtonDoAction(play, DO_ACTION_NEXT)) and inlines EnSob1_StartShopping; Idle inlines
 * SetupStartShopping, does not turn the Bomb Shop clerk's head to -0x2000 as mm does for ENSOB1_GET_SHOPTYPE ==
 * BOMB_SHOP, and passes CutsceneManager_Queue MM3D's second argument.
 */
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

void EnSob1_SetupStartShopping(PlayState* play, EnSob1* self, u8 skipHello) {
    if (!skipHello) {
        EnSob1_SetupAction(self, EnSob1_Hello);
    } else {
        EnSob1_StartShopping(play, self);
    }
}

void EnSob1_Idle(EnSob1* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->headRotTarget = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (self->cutsceneState == ENSOB1_CUTSCENESTATE_STOPPED) {
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            }
            self->csId = self->lookFowardCsId;
            CutsceneManager_Queue(self->csId, 1);
            self->cutsceneState = ENSOB1_CUTSCENESTATE_WAITING;
        }
        player->stateFlags2 |= PLAYER_STATE2_20000000;
        self->welcomeTextId = EnSob1_GetWelcome(self, play);
        Message_StartTextbox(play, self->welcomeTextId, &self->actor);
        EnSob1_SetupStartShopping(play, self, false);
    } else {
        if ((player->actor.world.pos.x >= self->posXZRange.xMin &&
             player->actor.world.pos.x <= self->posXZRange.xMax) &&
            (player->actor.world.pos.z >= self->posXZRange.zMin &&
             player->actor.world.pos.z <= self->posXZRange.zMax)) {
            Actor_OfferTalk(&self->actor, play, 400.0f);
        }
        if (self->wasTalkedToWhileWalking == true) {
            self->wasTalkedToWhileWalking = false;
            EnSob1_SetupStartShopping(play, self, false);
        }
    }
}
}
