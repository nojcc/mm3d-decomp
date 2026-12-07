/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sob1/z_en_sob1.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the player, which is read as
 * the Actor it is rather than through GET_PLAYER's cast to Player; EnSob1_SetupAction is static here because MM3D
 * inlines it. MM3D's CutsceneManager_Queue and CutsceneManager_IsNext take a second argument (1 and 0). FUN_003b4df4 is
 * mm's EnSob1_LookToShelf; three game functions share its code, so the name waits for evidence.
 * EnSob1_ResetItemPosition is static: MM3D inlines it into EnSob1_ContinueShopping, which reads the player through
 * GET_PLAYER as mm does.
 * EnSob1_SetupItemPurchased: mm's `msgMode = MSGMODE_TEXT_CLOSING; stateTimer = 4;` is
 * FUN_001d17fc(MessageMgr_Get()->window, 1), and CutsceneManager_Queue takes MM3D's second argument.
 */
#include "game/actors/En_Sob1/z_en_sob1.h"

extern "C" {

static void EnSob1_SetupAction(EnSob1* self, EnSob1ActionFunc action) {
    self->actionFunc = action;
}

void EnSob1_SetupWalk(EnSob1* self, PlayState* play) {
    Actor* player = play->actorCtx.actorLists[ACTORCAT_PLAYER].head;

    if ((player->world.pos.x >= 0.0f) && (player->world.pos.x <= 390.0f) && (player->world.pos.z >= 72.0f) &&
        (player->world.pos.z <= 365.0f)) {
        EnSob1_SetupAction(self, EnSob1_Walk);
    }
}

void FUN_003b4df4(EnSob1* self, PlayState* play) {
    if (self->cutsceneState == ENSOB1_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        self->cutsceneState = ENSOB1_CUTSCENESTATE_STOPPED;
    }
    if (self->cutsceneState == ENSOB1_CUTSCENESTATE_STOPPED) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        self->csId = self->lookToShelfCsId;
        CutsceneManager_Queue(self->csId, 1);
        self->cutsceneState = ENSOB1_CUTSCENESTATE_WAITING;
    } else if (self->cutsceneState == ENSOB1_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENSOB1_CUTSCENESTATE_PLAYING;
            EnSob1_UpdateCursorPos(play, self);
            EnSob1_SetupAction(self, EnSob1_BrowseShelf);
            Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
}

void EnSob1_LookToShopkeeperFromShelf(EnSob1* self, PlayState* play) {
    if (self->cutsceneState == ENSOB1_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        self->cutsceneState = ENSOB1_CUTSCENESTATE_STOPPED;
    }
    if (self->cutsceneState == ENSOB1_CUTSCENESTATE_STOPPED) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        self->csId = self->lookToShopkeeperCsId;
        CutsceneManager_Queue(self->csId, 1);
        self->cutsceneState = ENSOB1_CUTSCENESTATE_WAITING;
    } else if (self->cutsceneState == ENSOB1_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENSOB1_CUTSCENESTATE_PLAYING;
            EnSob1_StartShopping(play, self);
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
}

void EnSob1_ItemPurchased(EnSob1* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->cutsceneState == ENSOB1_CUTSCENESTATE_STOPPED) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            player->stateFlags2 |= PLAYER_STATE2_20000000;
            EnSob1_SetupAction(self, EnSob1_ContinueShopping);
            self->cutsceneState = ENSOB1_CUTSCENESTATE_PLAYING;
        } else {
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            }
            self->csId = self->lookToShopkeeperCsId;
            CutsceneManager_Queue(self->csId, 1);
        }
    }
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_ContinueTextbox(play, 0x647);
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}

static void EnSob1_ResetItemPosition(EnSob1* self) {
    self->shopItemSelectedTween = 0.0f;
    EnSob1_PositionSelectedItem(self);
}

void EnSob1_ContinueShopping(EnSob1* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    EnGirlA* item;

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        EnSob1_ResetItemPosition(self);
        item = self->items[self->cursorIndex];
        item->restockFunc(play, item);
        player->actor.shape.rot.y += 0x8000;
        player->stateFlags2 |= PLAYER_STATE2_20000000;
        Message_StartTextbox(play, self->welcomeTextId, &self->actor);
        EnSob1_SetupStartShopping(play, self, true);
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 200.0f, PLAYER_IA_MINUS1);
    }
}

void EnSob1_SetupItemPurchased(EnSob1* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        EnSob1_SetupAction(self, EnSob1_ItemPurchased);
        if (self->cutsceneState == ENSOB1_CUTSCENESTATE_STOPPED) {
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            }
            self->csId = self->lookToShopkeeperCsId;
            CutsceneManager_Queue(self->csId, 1);
        }
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}
}
