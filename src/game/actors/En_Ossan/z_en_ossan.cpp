/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ossan/z_en_ossan.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and these MM3D differences:
 * CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1), and FUN_002eb468 and
 * FUN_0032eb84 (mm's EnOssan_LookToLeftShelf and EnOssan_LookToRightShelf; three game functions share their code, so
 * the names wait for evidence) do not clear stickAccumX. EnOssan_SetupItemPurchased closes the message window with
 * MM3D's FUN_001d17fc(MessageMgr_Get()->window, 1) where mm sets msgMode to MSGMODE_TEXT_CLOSING and stateTimer
 * to 4.
 * FUN_002eb540 is mm's EnOssan_CanBuy; two game functions share its code, so the name waits for evidence.
 * FUN_002eb540, EnOssan_CursorUpDown and EnOssan_ContinueShopping: EnOssan_TestEndInteraction and
 * EnOssan_ResetItemPosition are static because MM3D inlines them. EnOssan_TestEndInteraction reads B in the
 * game state's input with CHECK_BTN_ANY where mm has CHECK_BTN_ALL (the same test for one button).
 * EnOssan_CursorUpDown stores a found cursorIndex in an if/else-if chain where mm returns after storing it.
 * EnOssan_ContinueShopping does not set the A button's action (mm's Interface_SetAButtonDoAction(play,
 * DO_ACTION_DECIDE)), reads the answer with Message_GetChoiceIndex() (mm's play->msgCtx.choiceIndex) and offers
 * talk within 200.0f where mm has 100.0f.
 * EnOssan_Blink tests `eyeTexIndexTemp >= 3` where mm has `> 2`. EnOssan_TalkToShopkeeper calls
 * EnOssan_StartShopping (z_en_ossan_2.cpp) out of line. EnOssan_Idle offers talk within 200.0f (mm: 100.0f) to a
 * player with x in [-50, 50] and z in [-91, -50] (mm: [-40, 40] and [-91, -60]).
 */
#include "game/actors/En_Ossan/z_en_ossan.h"

extern "C" {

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

static s32 EnOssan_TestEndInteraction(EnOssan* self, PlayState* play, Input* input) {
    if (CHECK_BTN_ANY(input->buttonsPressed, PAD_B)) {
        EnOssan_EndInteraction(play, self);
        return true;
    }
    return false;
}

static void EnOssan_ResetItemPosition(EnOssan* self) {
    self->shopItemSelectedTween = 0.0f;
    EnOssan_PositionSelectedItem(self);
}

void FUN_002eb540(EnOssan* self, PlayState* play) {
    EnGirlA* item;

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->shopItemSelectedTween = 0.0f;
        EnOssan_ResetItemPosition(self);
        item = self->items[self->cursorIndex];
        item->restockFunc(play, item);
        self->actionFunc = self->prevActionFunc;
        Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
    }
}

void EnOssan_CursorUpDown(EnOssan* self) {
    u8 curTemp = self->cursorIndex;
    u8 curScanTemp;

    if (self->stickAccumY < 0) {
        curTemp &= (u8)~1;
        if (self->items[curTemp] != NULL) {
            self->cursorIndex = curTemp;
        } else if (curTemp < 4) {
            // cursorIndex on right shelf
            curScanTemp = curTemp + 2;
            if (curScanTemp >= 4) {
                curScanTemp = 0;
            }
            while (curScanTemp != curTemp) {
                if (self->items[curScanTemp] != NULL) {
                    self->cursorIndex = curScanTemp;
                    return;
                }
                curScanTemp += 2;
                if (curScanTemp >= 4) {
                    curScanTemp = 0;
                }
            }
        } else {
            // cursorIndex on left shelf
            curScanTemp = curTemp + 2;
            if (curScanTemp >= 8) {
                curScanTemp = 4;
            }
            while (curScanTemp != curTemp) {
                if (self->items[curScanTemp] != NULL) {
                    self->cursorIndex = curScanTemp;
                    return;
                }
                curScanTemp += 2;
                if (curScanTemp >= 8) {
                    curScanTemp = 4;
                }
            }
        }
    } else if (self->stickAccumY > 0) {
        curTemp |= 1;
        if (self->items[curTemp] != NULL) {
            self->cursorIndex = curTemp;
        } else if (curTemp < 4) {
            // cursorIndex on right shelf
            curScanTemp = curTemp + 2;
            if (curScanTemp >= 4) {
                curScanTemp = 1;
            }
            while (curScanTemp != curTemp) {
                if (self->items[curScanTemp] != NULL) {
                    self->cursorIndex = curScanTemp;
                    return;
                }
                curScanTemp += 2;
                if (curScanTemp >= 4) {
                    curScanTemp = 1;
                }
            }
        } else {
            // cursorIndex on left shelf
            curScanTemp = curTemp + 2;
            if (curScanTemp >= 8) {
                curScanTemp = 5;
            }
            while (curScanTemp != curTemp) {
                if (self->items[curScanTemp] != NULL) {
                    self->cursorIndex = curScanTemp;
                    return;
                }
                curScanTemp += 2;
                if (curScanTemp >= 8) {
                    curScanTemp = 5;
                }
            }
        }
    }
}

void EnOssan_ContinueShopping(EnOssan* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);
    Player* player = GET_PLAYER(play);
    EnGirlA* item;

    if (talkState == TEXT_STATE_CHOICE) {
        if (Message_ShouldAdvance(play)) {
            EnOssan_ResetItemPosition(self);
            item = self->items[self->cursorIndex];
            item->restockFunc(play, item);
            if (!EnOssan_TestEndInteraction(self, play, CONTROLLER1(&play->state))) {
                switch (Message_GetChoiceIndex()) {
                    case 0:
                        Audio_PlaySfx_MessageDecide();
                        player->actor.shape.rot.y = BINANG_ROT180(player->actor.shape.rot.y);
                        player->stateFlags2 |= PLAYER_STATE2_20000000;
                        Message_StartTextbox(play, self->textId, &self->actor);
                        EnOssan_SetupStartShopping(play, self, true);
                        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 200.0f, PLAYER_IA_MINUS1);
                        break;

                    case 1:
                    default:
                        Audio_PlaySfx_MessageCancel();
                        EnOssan_EndInteraction(play, self);
                        break;
                }
            }
        }
    } else if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        EnOssan_ResetItemPosition(self);
        item = self->items[self->cursorIndex];
        item->restockFunc(play, item);
        player->actor.shape.rot.y = BINANG_ROT180(player->actor.shape.rot.y);
        player->stateFlags2 |= PLAYER_STATE2_20000000;
        Message_StartTextbox(play, self->textId, &self->actor);
        EnOssan_SetupStartShopping(play, self, true);
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 200.0f, PLAYER_IA_MINUS1);
    }
}

void EnOssan_Blink(EnOssan* self) {
    s16 decr = self->blinkTimer - 1;
    s16 eyeTexIndexTemp;

    if (decr != 0) {
        self->blinkTimer = decr;
        return;
    }
    eyeTexIndexTemp = self->eyeTexIndex + 1;
    if (eyeTexIndexTemp >= 3) {
        self->eyeTexIndex = 0;
        self->blinkTimer = (s32)(Rand_ZeroOne() * 60.0f) + 20;
        self->blinkFunc = EnOssan_WaitForBlink;
    } else {
        self->eyeTexIndex = eyeTexIndexTemp;
        self->blinkTimer = 1;
    }
}

void EnOssan_WaitForBlink(EnOssan* self) {
    s16 decr = self->blinkTimer - 1;

    if (decr != 0) {
        self->blinkTimer = decr;
    } else {
        self->blinkFunc = EnOssan_Blink;
    }
}

void EnOssan_TalkToShopkeeper(EnOssan* self, PlayState* play) {
    AnimationInfoS* animationInfo = sEnOssanAnimationInfoList[self->actor.params];

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if ((self->animIndex == ANI_ANIM_APOLOGY_LOOP) && (self->actor.params == ENOSSAN_PART_TIME_WORKER)) {
            self->animIndex = ANI_ANIM_STANDING_NORMAL_LOOP_2;
            SubS_ChangeAnimationByInfoS(&self->skelAnime, animationInfo, ANI_ANIM_STANDING_NORMAL_LOOP_2);
        }
        EnOssan_StartShopping(play, self);
    }
}

void EnOssan_BuyItemWithFanfare(EnOssan* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        EnOssan_SetupAction(self, EnOssan_SetupItemPurchased);
    } else {
        Actor_OfferGetItem(&self->actor, play, self->items[self->cursorIndex]->getItemId, 300.0f, 300.0f);
    }
}

void EnOssan_Idle(EnOssan* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    SubS_UpdateFidgetTables(play, self->fidgetTableY, self->fidgetTableZ, ENOSSAN_LIMB_MAX);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        player->stateFlags2 |= PLAYER_STATE2_20000000;
        EnOssan_SetupAction(self, EnOssan_BeginInteraction);
        if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_STOPPED) {
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            }
            self->csId = self->lookToShopkeeperCsId;
            CutsceneManager_Queue(self->csId, 1);
            self->cutsceneState = ENOSSAN_CUTSCENESTATE_WAITING;
        }
    } else {
        if ((self->actor.xzDistToPlayer < 100.0f) && (player->actor.world.pos.x >= -50.0f) &&
            (player->actor.world.pos.x <= 50.0f) && (player->actor.world.pos.z >= -91.0f) &&
            (player->actor.world.pos.z <= -50.0f)) {
            Actor_OfferTalk(&self->actor, play, 200.0f);
        }
        if (self->actor.params == ENOSSAN_PART_TIME_WORKER) {
            Math_SmoothStepToS(&self->partTimerHeadRot.y, 0x1F40, 3, 0x7D0, 0);
        }
    }
}
}
