/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ossan/z_en_ossan.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and these MM3D differences:
 * CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1), and FUN_002eb468 and
 * FUN_0032eb84 (mm's EnOssan_LookToLeftShelf and EnOssan_LookToRightShelf; three game functions share their code, so
 * the names wait for evidence) do not clear stickAccumX. EnOssan_SetupItemPurchased closes the message window with
 * MM3D's FUN_001d17fc(MessageMgr_Get()->window, 1) where mm sets msgMode to MSGMODE_TEXT_CLOSING and stateTimer
 * to 4. */
#include "game/actors/En_Ossan/z_en_ossan.h"

extern "C" {

void FUN_002b9ddc(EnOssan* self) {
    s16 decr = self->blinkTimer - 1;

    if (decr != 0) {
        self->blinkTimer = decr;
    } else {
        self->blinkFunc = EnOssan_Blink;
    }
}

void FUN_0036fed4(EnOssan* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->actionFunc = self->prevActionFunc;
        Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
    }
}
static void EnOssan_SetupAction(EnOssan* self, EnOssanActionFunc action) {
    self->actionFunc = action;
}

#ifdef NON_MATCHING
// 17 words off: the game keeps thisx and this in two registers, and the save data base in r6.
static void EnOssan_CheckValidSpawn(EnOssan* self) {
    switch (gCommonData.save.day) {
        case 1:
        case 2:
            if ((CURRENT_TIME <= CLOCK_TIME(21, 30)) && (CURRENT_TIME > CLOCK_TIME(6, 0))) {
                if (self->actor.params != ENOSSAN_CURIOSITY_SHOP_MAN) {
                    Actor_Kill(&self->actor);
                }
            } else if (self->actor.params == ENOSSAN_CURIOSITY_SHOP_MAN) {
                Actor_Kill(&self->actor);
            }
            break;

        case 3:
            if (self->actor.params == ENOSSAN_CURIOSITY_SHOP_MAN) {
                Actor_Kill(&self->actor);
            }
            if ((CURRENT_TIME > CLOCK_TIME(22, 0)) || (CURRENT_TIME < CLOCK_TIME(6, 0))) {
                if (self->actor.params != ENOSSAN_CURIOSITY_SHOP_MAN) {
                    Actor_Kill(&self->actor);
                }
            }
            break;

        default:
            break;
    }
}

void EnOssan_Init(Actor* thisx, PlayState* play) {
    EnOssan* self = (EnOssan*)thisx;
    s16 objectId;

    if ((self->actor.params > ENOSSAN_PART_TIME_WORKER) && (self->actor.params < ENOSSAN_CURIOSITY_SHOP_MAN)) {
        //! @bug: Impossible to reach, && should be an ||
        Actor_Kill(&self->actor);
        return;
    }
    objectId = sEnOssanObjectIds[thisx->params];
    self->objectSlot = Object_GetSlot(&play->objectCtx, objectId);
    if (self->objectSlot < 0) {
        Actor_Kill(thisx);
        return;
    }
    EnOssan_CheckValidSpawn(self);
    Actor_ProcessInitChain(&self->actor, sEnOssanInitChain);
    EnOssan_SetupAction(self, EnOssan_InitShop);
}
#endif

void EnOssan_ItemPurchased(EnOssan* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_STOPPED) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            player->stateFlags2 |= PLAYER_STATE2_20000000;
            EnOssan_SetupAction(self, EnOssan_ContinueShopping);
            self->cutsceneState = ENOSSAN_CUTSCENESTATE_PLAYING;
        } else {
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            }
            self->csId = self->lookToShopkeeperCsId;
            CutsceneManager_Queue(self->csId, 1);
        }
    }
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_ContinueTextbox(play, 0x642);
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
    }
}

void FUN_002eb468(EnOssan* self, PlayState* play) {
    if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        self->cutsceneState = ENOSSAN_CUTSCENESTATE_STOPPED;
    }
    if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_STOPPED) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        self->csId = self->lookToLeftShelfCsId;
        CutsceneManager_Queue(self->csId, 1);
        self->cutsceneState = ENOSSAN_CUTSCENESTATE_WAITING;
    } else if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENOSSAN_CUTSCENESTATE_PLAYING;
            EnOssan_UpdateCursorPos(play, self);
            EnOssan_SetupAction(self, EnOssan_BrowseLeftShelf);
            Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
}

void FUN_0032eb84(EnOssan* self, PlayState* play) {
    if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        self->cutsceneState = ENOSSAN_CUTSCENESTATE_STOPPED;
    }
    if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_STOPPED) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        self->csId = self->lookToRightShelfCsId;
        CutsceneManager_Queue(self->csId, 1);
        self->cutsceneState = ENOSSAN_CUTSCENESTATE_WAITING;
    } else if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENOSSAN_CUTSCENESTATE_PLAYING;
            EnOssan_UpdateCursorPos(play, self);
            EnOssan_SetupAction(self, EnOssan_BrowseRightShelf);
            Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
}

void EnOssan_LookToShopkeeperFromShelf(EnOssan* self, PlayState* play) {
    if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_PLAYING) {
        CutsceneManager_Stop(self->csId);
        self->cutsceneState = ENOSSAN_CUTSCENESTATE_STOPPED;
    }
    if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_STOPPED) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        self->csId = self->lookToShopKeeperFromShelfCsId;
        CutsceneManager_Queue(self->csId, 1);
        self->cutsceneState = ENOSSAN_CUTSCENESTATE_WAITING;
    } else if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENOSSAN_CUTSCENESTATE_PLAYING;
            EnOssan_UpdateCursorPos(play, self);
            EnOssan_StartShopping(play, self);
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
}

void EnOssan_SetupItemPurchased(EnOssan* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        EnOssan_SetupAction(self, EnOssan_ItemPurchased);
        if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_STOPPED) {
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
