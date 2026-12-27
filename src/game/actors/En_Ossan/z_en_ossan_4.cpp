/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ossan/z_en_ossan.c.
 * FUN_002eb0c4, mm's EnOssan_SelectItem, with its helpers inlined. `this` is `self`. MM3D's: the A button's action is
 * not set (0x2EB130); B is tested with CHECK_BTN_ANY (0x2EB13C); the choice is Message_GetChoiceIndex() (0x2EB180); the
 * message window is closed with FUN_001d17fc (0x2EB294); and a buy result of 10 has its own texts (the table at
 * 0x2EB1F4). The text id tables are const: the game keeps them among its constants (0x624DFE to 0x624E12). */
#include "game/actors/En_Ossan/z_en_ossan.h"

extern "C" {

#ifdef NON_MATCHING
// About 29 words off. The game forms the controller's address right after Message_GetState (0x2EB0F0) and keeps it;
// with it in a local, which mm does not have here, this matches, but nothing else shows that MM3D's source has one.
static const u16 sNeedEmptyBottleTextIds[] = { 0x6BC, 0x6D9 };
static const u16 sNeedRupeesTextIds[] = { 0x6BD, 0x6DA };
static const u16 sNoRoomTextIds[] = { 0x6BE, 0x6DB };
static const u16 sBuySuccessTextIds[] = { 0x6BF, 0x6DC };
static const u16 sCannotGetNowTextIds[] = { 0x6C0, 0x6DD };
static const u16 sResult10TextIds[] = { 0x6DF, 0x6E0 }; // MM3D's

static void EnOssan_SetupAction(EnOssan* self, EnOssanActionFunc action) {
    self->actionFunc = action;
}

static void EnOssan_SetupBuyItemWithFanfare(PlayState* play, EnOssan* self) {
    Player* player = GET_PLAYER(play);

    Actor_OfferGetItem(&self->actor, play, self->items[self->cursorIndex]->getItemId, 300.0f, 300.0f);
    FUN_001d17fc(MessageMgr_Get()->window, 1);
    player->stateFlags2 &= ~PLAYER_STATE2_20000000;
    Interface_SetHudVisibility(HUD_VISIBILITY_ALL);
    self->drawCursor = 0;
    EnOssan_SetupAction(self, EnOssan_BuyItemWithFanfare);
}

static void EnOssan_SetupCannotBuy(PlayState* play, EnOssan* self, u16 textId) {
    Message_ContinueTextbox(play, textId);
    EnOssan_SetupAction(self, FUN_0036fed4);
}

static void EnOssan_SetupBuy(PlayState* play, EnOssan* self, u16 textId) {
    Message_ContinueTextbox(play, textId);
    EnOssan_SetupAction(self, FUN_002eb540);
}

static void EnOssan_HandleCanBuyItem(PlayState* play, EnOssan* self) {
    EnGirlA* item = self->items[self->cursorIndex];

    switch (item->canBuyFunc(play, item)) {
        case CANBUY_RESULT_SUCCESS_1:
            if (self->cutsceneState == ENOSSAN_CUTSCENESTATE_PLAYING) {
                CutsceneManager_Stop(self->csId);
                self->cutsceneState = ENOSSAN_CUTSCENESTATE_STOPPED;
            }
            Audio_PlaySfx_MessageDecide();
            item->buyFanfareFunc(play, item);
            EnOssan_SetupBuyItemWithFanfare(play, self);
            self->drawCursor = 0;
            self->shopItemSelectedTween = 0.0f;
            item->boughtFunc(play, item);
            break;

        case CANBUY_RESULT_SUCCESS_2:
            Audio_PlaySfx_MessageDecide();
            item->buyFunc(play, item);
            EnOssan_SetupBuy(play, self, sBuySuccessTextIds[self->actor.params]);
            self->drawCursor = 0;
            self->shopItemSelectedTween = 0.0f;
            item->boughtFunc(play, item);
            break;

        case CANBUY_RESULT_NO_ROOM:
        case CANBUY_RESULT_NO_ROOM_2:
            Audio_PlaySfx(NA_SE_SY_ERROR);
            EnOssan_SetupCannotBuy(play, self, sNoRoomTextIds[self->actor.params]);
            break;

        case CANBUY_RESULT_NEED_EMPTY_BOTTLE:
            Audio_PlaySfx(NA_SE_SY_ERROR);
            EnOssan_SetupCannotBuy(play, self, sNeedEmptyBottleTextIds[self->actor.params]);
            break;

        case CANBUY_RESULT_NEED_RUPEES:
            Audio_PlaySfx(NA_SE_SY_ERROR);
            EnOssan_SetupCannotBuy(play, self, sNeedRupeesTextIds[self->actor.params]);
            break;

        case CANBUY_RESULT_CANNOT_GET_NOW_2:
            Audio_PlaySfx(NA_SE_SY_ERROR);
            EnOssan_SetupCannotBuy(play, self, sCannotGetNowTextIds[self->actor.params]);
            break;

        case CANBUY_RESULT_CANNOT_GET_NOW:
            Audio_PlaySfx(NA_SE_SY_ERROR);
            EnOssan_SetupCannotBuy(play, self, sNoRoomTextIds[self->actor.params]);
            break;

        case 10: // MM3D's
            Audio_PlaySfx(NA_SE_SY_ERROR);
            EnOssan_SetupCannotBuy(play, self, sResult10TextIds[self->actor.params]);
            break;

        default:
            break;
    }
}

static s32 EnOssan_TestCancelOption(EnOssan* self, PlayState* play, Input* input) {
    if (CHECK_BTN_ANY(input->buttonsPressed, PAD_B)) {
        self->actionFunc = self->prevActionFunc;
        Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
        return true;
    }
    return false;
}

static s32 EnOssan_TakeItemOffShelf(EnOssan* self) {
    Math_ApproachF(&self->shopItemSelectedTween, 1.0f, 1.0f, 0.15f);
    if (self->shopItemSelectedTween >= 0.85f) {
        self->shopItemSelectedTween = 1.0f;
    }
    EnOssan_PositionSelectedItem(self);
    if (self->shopItemSelectedTween == 1.0f) {
        return true;
    }
    return false;
}

void FUN_002eb0c4(EnOssan* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (EnOssan_TakeItemOffShelf(self) && (talkState == TEXT_STATE_CHOICE)) {
        if (!EnOssan_TestCancelOption(self, play, CONTROLLER1(&play->state)) && Message_ShouldAdvance(play)) {
            switch (Message_GetChoiceIndex()) {
                case 0:
                    EnOssan_HandleCanBuyItem(play, self);
                    break;

                case 1:
                    Audio_PlaySfx_MessageCancel();
                    self->actionFunc = self->prevActionFunc;
                    Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
                    break;

                default:
                    break;
            }
        }
    }
}
#endif
}
