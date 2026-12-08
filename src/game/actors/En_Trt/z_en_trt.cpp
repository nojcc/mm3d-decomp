/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnTrt_GetItemTextId is static:
 * MM3D inlines it. MM3D's CutsceneManager_Queue and CutsceneManager_IsNext take a second argument (1 and 0).
 * EnTrt_ResetItemPosition is static: MM3D inlines it into EnTrt_CanBuy.
 */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

void EnTrt_Goodbye(EnTrt* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (self->textId) {
            case 0x886:
                self->textId = 0x887;
                Message_ContinueTextbox(play, self->textId);
                break;

            case 0x887:
            case 0x88B:
                EnTrt_EndInteraction(play, self);
                break;

            default:
                break;
        }
    }
}

// MM3D's frame counts: 30 and 6 where mm has 20 and 3; it tests the eye index against 3, mm against 2.
void EnTrt_NodOff(EnTrt* self) {
    s16 decr = self->blinkTimer - 1;
    s16 eyeTexIndex;

    if (decr != 0) {
        self->blinkTimer = decr;
        return;
    }
    eyeTexIndex = self->eyeTexIndex + 1;
    if (eyeTexIndex >= 3) {
        self->eyeTexIndex = 1;
        self->blinkTimer = 30;
    } else {
        self->eyeTexIndex = eyeTexIndex;
        self->blinkTimer = 6;
    }
}
#ifdef NON_MATCHING
// 3 words off: MM3D computes &play->msgCtx into r0 for Message_GetState and copies it to r7, where this computes it
// in r7 (with &play->msgCtx in place of the local, r7 and r8 swap and it is 5 off). MM3D closes the text through the
// message window (FUN_001ccdc4) where mm sets msgCtx.msgMode, and its text id is 0x972 where mm's is 0x83C.
void EnTrt_TryToGiveRedPotion(EnTrt* self, PlayState* play) {
    MessageContext* msgCtx = &play->msgCtx;

    if ((Message_GetState(msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->textId == 0x972) {
            if (Inventory_HasEmptyBottle()) {
                if (self->cutsceneState == ENTRT_CUTSCENESTATE_PLAYING) {
                    CutsceneManager_Stop(self->csId);
                    self->cutsceneState = ENTRT_CUTSCENESTATE_STOPPED;
                }
                FUN_001ccdc4(MessageMgr_Get()->window, msgCtx, MSGMODE_TEXT_CLOSING);
                play->msgCtx.stateTimer = 4;
                self->actionFunc = EnTrt_GiveRedPotionForKoume;
            } else {
                self->prevTextId = self->textId;
                self->textId = 0x88E;
                SET_WEEKEVENTREG(WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_SHOP);
                Message_StartTextbox(play, self->textId, &self->actor);
                self->actionFunc = EnTrt_EndConversation;
            }
        } else {
            self->textId = 0x972;
            Message_StartTextbox(play, self->textId, &self->actor);
        }
    }
}
#endif

static u16 EnTrt_GetItemTextId(EnTrt* self) {
    EnGirlA* item = self->items[self->cursorIndex];

    if ((item->actor.params == SI_POTION_BLUE) && !(self->flags & ENTRT_GIVEN_MUSHROOM)) {
        return 0x880;
    }
    return item->actor.textId;
}

void EnTrt_LookToShelf(EnTrt* self, PlayState* play) {
    if (self->cutsceneState == ENTRT_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        self->cutsceneState = ENTRT_CUTSCENESTATE_STOPPED;
    }
    if (self->cutsceneState == ENTRT_CUTSCENESTATE_STOPPED) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        self->csId = self->lookToShelfCsId;
        CutsceneManager_Queue(self->csId, 1);
        self->cutsceneState = ENTRT_CUTSCENESTATE_WAITING;
    } else if (self->cutsceneState == ENTRT_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENTRT_CUTSCENESTATE_PLAYING;
            EnTrt_UpdateCursorPos(play, self);
            self->actionFunc = EnTrt_BrowseShelf;
            Message_ContinueTextbox(play, EnTrt_GetItemTextId(self));
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
}

#ifdef NON_MATCHING
// 1 word short: the game loads the NULL player's &stateFlags2 (0x11DB4) from the literal pool where this builds it as
// 0x11000 plus 0xDB4 in the load and store.
void EnTrt_GivenRedPotionForKoume(EnTrt* self, PlayState* play) {
    //! @bug: player is set to NULL not PLAYER
    Player* player = NULL;

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        if (self->cutsceneState == ENTRT_CUTSCENESTATE_STOPPED) {
            if (CutsceneManager_IsNext(self->csId, 0)) {
                CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
                player->stateFlags2 |= PLAYER_STATE2_20000000;
                //! @bug: EnTrt_ContinueShopping gets overwritten by EnTrt_ItemGiven
                self->actionFunc = EnTrt_ContinueShopping;
                self->cutsceneState = ENTRT_CUTSCENESTATE_PLAYING;
            } else {
                if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                    CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
                }
                self->csId = self->lookToShopkeeperCsId;
                CutsceneManager_Queue(self->csId, 1);
            }
        }
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
        self->actionFunc = EnTrt_ItemGiven;
    }
}
#endif

void EnTrt_LookToShopkeeperFromShelf(EnTrt* self, PlayState* play) {
    if (self->cutsceneState == ENTRT_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        self->cutsceneState = ENTRT_CUTSCENESTATE_STOPPED;
    }
    if (self->cutsceneState == ENTRT_CUTSCENESTATE_STOPPED) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        self->csId = self->lookToShopkeeperCsId;
        CutsceneManager_Queue(self->csId, 1);
        self->cutsceneState = ENTRT_CUTSCENESTATE_WAITING;
    } else if (self->cutsceneState == ENTRT_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENTRT_CUTSCENESTATE_PLAYING;
            EnTrt_StartShopping(play, self);
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
}

void EnTrt_TryToGiveRedPotionAfterSurprised(EnTrt* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    self->blinkFunc = EnTrt_Blink;
    if ((talkState == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        if (Inventory_HasEmptyBottle() || !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_KOTAKE_BOTTLE)) {
            if (self->cutsceneState == ENTRT_CUTSCENESTATE_PLAYING) {
                CutsceneManager_Stop(self->csId);
                self->cutsceneState = ENTRT_CUTSCENESTATE_STOPPED;
            }
            self->actionFunc = EnTrt_GiveRedPotionForKoume;
        } else {
            self->prevTextId = self->textId;
            self->textId = 0x88E;
            SET_WEEKEVENTREG(WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_SHOP);
            Message_StartTextbox(play, self->textId, &self->actor);
            self->actionFunc = EnTrt_EndConversation;
        }
    }
}

void EnTrt_GiveRedPotionForKoume(EnTrt* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_KOTAKE_BOTTLE)) {
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_KOTAKE_BOTTLE);
        }
        SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_RED_POTION_FOR_KOUME);
        player->stateFlags2 &= ~PLAYER_STATE2_20000000;
        self->actionFunc = EnTrt_GivenRedPotionForKoume;
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_KOTAKE_BOTTLE)) {
        Actor_OfferGetItem(&self->actor, play, GI_POTION_RED, 300.0f, 300.0f);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_POTION_RED_BOTTLE, 300.0f, 300.0f);
    }
}

static void EnTrt_ResetItemPosition(EnTrt* self) {
    self->shopItemSelectedTween = 0.0f;
    EnTrt_PositionSelectedItem(self);
}

void EnTrt_CanBuy(EnTrt* self, PlayState* play) {
    EnGirlA* item;

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->shopItemSelectedTween = 0.0f;
        EnTrt_ResetItemPosition(self);
        item = self->items[self->cursorIndex];
        item->restockFunc(play, item);
        self->actionFunc = self->prevActionFunc;
        Message_ContinueTextbox(play, EnTrt_GetItemTextId(self));
    }
}

void FUN_002470f0(EnTrt* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        EnTrt_EndInteraction(play, self);
    }
}
}
