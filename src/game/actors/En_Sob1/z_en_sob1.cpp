/* armcc 5.04 b82. EnSob1_BrowseShelf is NON_MATCHING: see it. */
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
 * FUN_0036fab0 (mm's EnSob1_CanBuy) and EnSob1_GetWelcome are mm's but for `self`; GetWelcome stays out of line for
 * EnSob1_Idle (z_en_sob1_2.cpp). EnSob1_BrowseShelf: EnSob1_ReturnItemToShelf, EnSob1_TestEndInteraction,
 * EnSob1_TestItemSelected, EnSob1_HasPlayerSelectedItem, EnSob1_SetupLookToShopkeeperFromShelf and
 * EnSob1_CursorLeftRight are static: MM3D inlines them. MM3D's: BrowseShelf does not set the A button's action (mm's
 * Interface_SetAButtonDoAction(play, DO_ACTION_DECIDE));
 * TestItemSelected asks FUN_001c4e2c (Message_GetState's body) for
 * TEXT_STATE_CHOICE where mm reads msgCtx->textboxEndType for a two- or three-choice box, and otherwise takes A or B
 * (mm: A, B or C-up), as PAD_A and PAD_B, tested with CHECK_BTN_ANY (mm: CHECK_BTN_ALL), as in En_Ossan;
 * CursorLeftRight moves the cursor only while unk_C08 is set.
 * EnSob1_WaitForBlink, EnSob1_Blink and FUN_003dc190 (mm's EnSob1_CannotBuy) are mm's but for `self`; EnSob1_Blink
 * tests `eyeTextureIndexTemp >= 3` where mm has `> 2`.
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

void FUN_0036fab0(EnSob1* self, PlayState* play) {
    EnGirlA* item;

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->shopItemSelectedTween = 0.0f;
        EnSob1_ResetItemPosition(self);
        item = self->items[self->cursorIndex];
        item->restockFunc(play, item);
        self->actionFunc = self->prevActionFunc;
        Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
    }
}

u16 EnSob1_GetWelcome(EnSob1* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->shopType == BOMB_SHOP) {
        switch (Player_GetMask(play)) {
            case PLAYER_MASK_NONE:
            case PLAYER_MASK_BUNNY:
            case PLAYER_MASK_POSTMAN:
                return 0x644;

            case PLAYER_MASK_GORON:
            case PLAYER_MASK_ZORA:
            case PLAYER_MASK_DEKU:
                return 0x64B;

            case PLAYER_MASK_TRUTH:
            case PLAYER_MASK_ALL_NIGHT:
            case PLAYER_MASK_KEATON:
            case PLAYER_MASK_ROMANI:
            case PLAYER_MASK_GREAT_FAIRY:
            case PLAYER_MASK_DON_GERO:
            case PLAYER_MASK_KAMARO:
            case PLAYER_MASK_BREMEN:
            case PLAYER_MASK_SCENTS:
                return 0x685;

            case PLAYER_MASK_GARO:
            case PLAYER_MASK_CIRCUS_LEADER:
            case PLAYER_MASK_GIBDO:
            case PLAYER_MASK_CAPTAIN:
                return 0x686;

            case PLAYER_MASK_COUPLE:
                return 0x687;

            case PLAYER_MASK_STONE:
                return 0x688;

            case PLAYER_MASK_BLAST:
                return 0x689;

            case PLAYER_MASK_KAFEIS_MASK:
                return 0x68A;

            default:
                break;
        }
    } else if (self->shopType == ZORA_SHOP) {
        switch (player->transformation) {
            case PLAYER_FORM_HUMAN:
                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_HUMAN)) {
                    return 0x12CF;
                } else {
                    SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_HUMAN);
                    return 0x12CE;
                }

            case PLAYER_FORM_DEKU:
                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_DEKU)) {
                    return 0x12D1;
                } else {
                    SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_DEKU);
                    return 0x12D0;
                }

            case PLAYER_FORM_GORON:
                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_GORON)) {
                    return 0x12D3;
                } else {
                    SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_GORON);
                    return 0x12D2;
                }

            case PLAYER_FORM_ZORA:
                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_ZORA)) {
                    return 0x12D5;
                } else {
                    SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_ZORA_SHOPKEEPER_AS_ZORA);
                    return 0x12D4;
                }

            default:
                return 0x12CE;
        }
    } else if (self->shopType == GORON_SHOP) {
        if (player->transformation != PLAYER_FORM_GORON) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_AS_NON_GORON)) {
                return 0xBB9;
            } else {
                SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_AS_NON_GORON);
                return 0xBB8;
            }
        } else {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_AS_GORON)) {
                return 0xBBB;
            } else {
                SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_AS_GORON);
                return 0xBBA;
            }
        }
    } else if (self->shopType == GORON_SHOP_SPRING) {
        if (player->transformation != PLAYER_FORM_GORON) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_SPRING_AS_NON_GORON)) {
                return 0xBBD;
            } else {
                SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_SPRING_AS_NON_GORON);
                return 0xBBC;
            }
        } else {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_SPRING_AS_GORON)) {
                return 0xBBF;
            } else {
                SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_GORON_SHOPKEEPER_SPRING_AS_GORON);
                return 0xBBE;
            }
        }
    }

    return 0;
}

#ifdef NON_MATCHING
static s32 EnSob1_ReturnItemToShelf(EnSob1* self) {
    Math_ApproachF(&self->shopItemSelectedTween, 0.0f, 1.0f, 0.15f);
    if (self->shopItemSelectedTween <= 0.15f) {
        self->shopItemSelectedTween = 0.0f;
    }
    EnSob1_PositionSelectedItem(self);
    if (self->shopItemSelectedTween == 0.0f) {
        return true;
    }
    return false;
}

static s32 EnSob1_TestEndInteraction(EnSob1* self, PlayState* play, Input* input) {
    if (CHECK_BTN_ANY(input->buttonsPressed, PAD_B)) {
        if (self->shopType == BOMB_SHOP) {
            EnSob1_BombShopkeeper_EndInteraction(self, play);
        } else {
            EnSob1_EndInteraction(play, self);
        }
        return true;
    }
    return false;
}

static bool EnSob1_TestItemSelected(PlayState* play) {
    MessageContext* msgCtx = &play->msgCtx;

    if (FUN_001c4e2c(MessageMgr_Get()->window, msgCtx) == TEXT_STATE_CHOICE) {
        return CHECK_BTN_ANY(CONTROLLER1(&play->state)->buttonsPressed, PAD_A);
    }
    return CHECK_BTN_ANY(CONTROLLER1(&play->state)->buttonsPressed, PAD_A) ||
           CHECK_BTN_ANY(CONTROLLER1(&play->state)->buttonsPressed, PAD_B);
}

static s32 EnSob1_HasPlayerSelectedItem(PlayState* play, EnSob1* self, Input* input) {
    EnGirlA* item = self->items[self->cursorIndex];

    if (EnSob1_TestEndInteraction(self, play, input)) {
        return true;
    }
    if (EnSob1_TestItemSelected(play)) {
        if (!item->isOutOfStock) {
            self->prevActionFunc = self->actionFunc;
            Message_ContinueTextbox(play, self->items[self->cursorIndex]->choiceTextId);
            Audio_PlaySfx(NA_SE_SY_DECIDE);
            self->stickLeftPrompt.isEnabled = false;
            self->stickRightPrompt.isEnabled = false;
            self->drawCursor = 0;
            EnSob1_SetupAction(self, EnSob1_SelectItem);
        } else {
            Audio_PlaySfx(NA_SE_SY_ERROR);
        }
        return true;
    }
    return false;
}

static void EnSob1_SetupLookToShopkeeperFromShelf(PlayState* play, EnSob1* self) {
    Audio_PlaySfx(NA_SE_SY_CURSOR);
    self->drawCursor = 0;
    EnSob1_SetupAction(self, EnSob1_LookToShopkeeperFromShelf);
}

static void EnSob1_CursorLeftRight(PlayState* play, EnSob1* self) {
    u8 curTemp = self->cursorIndex;

    if (self->unk_C08) {
        if (self->stickAccumX < 0) {
            if (curTemp != 2) {
                curTemp++;
            } else {
                EnSob1_SetupLookToShopkeeperFromShelf(play, self);
            }
            if (self->items[curTemp] != NULL) {
                self->cursorIndex = curTemp;
            }
        } else if (self->stickAccumX > 0) {
            if (curTemp != 0) {
                curTemp--;
            }
            if (self->items[curTemp] != NULL) {
                self->cursorIndex = curTemp;
            }
        }
    }
}

// About 17 words off, one word short: the game forms the address of the game state's input once at the start
// (0x4681B0), armcc reads through play. A local for it matches, which mm's does not have.
void EnSob1_BrowseShelf(EnSob1* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);
    u8 prevCursorIndex = self->cursorIndex;
    u8 cursorIndex;

    if (!EnSob1_ReturnItemToShelf(self)) {
        self->delayTimer = 3;
    } else if (self->delayTimer != 0) {
        self->delayTimer--;
    } else {
        self->drawCursor = 0xFF;
        self->stickLeftPrompt.isEnabled = true;
        EnSob1_UpdateCursorPos(play, self);
        if (talkState == TEXT_STATE_EVENT) {
            if (!EnSob1_HasPlayerSelectedItem(play, self, CONTROLLER1(&play->state))) {
                EnSob1_CursorLeftRight(play, self);
                cursorIndex = self->cursorIndex;
                if (cursorIndex != prevCursorIndex) {
                    Message_ContinueTextbox(play, self->items[cursorIndex]->actor.textId);
                    Audio_PlaySfx(NA_SE_SY_CURSOR);
                }
            }
        }
    }
}
#endif

void EnSob1_WaitForBlink(EnSob1* self) {
    s16 decr = self->blinkTimer - 1;

    if (decr != 0) {
        self->blinkTimer = decr;
    } else {
        self->blinkFunc = EnSob1_Blink;
    }
}

void EnSob1_Blink(EnSob1* self) {
    s16 decr = self->blinkTimer - 1;
    s16 eyeTextureIndexTemp;

    if (decr != 0) {
        self->blinkTimer = decr;
        return;
    }
    eyeTextureIndexTemp = self->eyeTexIndex + 1;
    if (eyeTextureIndexTemp >= 3) {
        self->eyeTexIndex = 0;
        self->blinkTimer = (s32)(Rand_ZeroOne() * 60.0f) + 20;
        self->blinkFunc = EnSob1_WaitForBlink;
    } else {
        self->eyeTexIndex = eyeTextureIndexTemp;
        self->blinkTimer = 1;
    }
}

void FUN_003dc190(EnSob1* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->actionFunc = self->prevActionFunc;
        Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
    }
}

void EnSob1_TalkingToShopkeeper(EnSob1* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        EnSob1_StartShopping(play, self);
    }
}
}
