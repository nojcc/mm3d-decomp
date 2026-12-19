/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Trt/z_en_trt.c.
 * FUN_0026acb0: MM3D's own action, the TEXT_STATE_EVENT branch of mm's EnTrt_SelectItem (the free blue potion),
 * with EnTrt_SetupCannotBuy and EnTrt_SetupBuyItemWithFanfare inlined. `this` is `self`. MM3D's: the error text is
 * 0xA3D (mm's 0x846); the offer uses cursor 2 while textId is 0x881 and then restores the cursor, as
 * EnTrt_BuyItemWithFanfare does; the message closes with FUN_001d17fc(MessageMgr_Get()->window, 1) (mm sets msgMode
 * and stateTimer). */
#include "game/actors/En_Trt/z_en_trt.h"

extern "C" {

static void EnTrt_SetupBuyItemWithFanfare(PlayState* play, EnTrt* self) {
    Player* player = GET_PLAYER(play);
    u8 prevCursorIndex = 0;

    if (self->textId == 0x881) {
        prevCursorIndex = self->cursorIndex;
        self->cursorIndex = 2;
    }
    Actor_OfferGetItem(&self->actor, play, self->items[self->cursorIndex]->getItemId, 300.0f, 300.0f);
    if (self->textId == 0x881) {
        self->cursorIndex = prevCursorIndex;
    }
    FUN_001d17fc(MessageMgr_Get()->window, 1);
    player->stateFlags2 &= ~PLAYER_STATE2_20000000;
    Interface_SetHudVisibility(HUD_VISIBILITY_ALL);
    self->drawCursor = 0;
    self->actionFunc = EnTrt_BuyItemWithFanfare;
}

static void EnTrt_SetupCannotBuy(PlayState* play, EnTrt* self, u16 textId) {
    Message_ContinueTextbox(play, textId);
    self->actionFunc = EnTrt_CannotBuy;
}

void FUN_0026acb0(EnTrt* self, PlayState* play) {
    EnGirlA* item = self->items[self->cursorIndex];

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (!Inventory_HasEmptyBottle()) {
            Audio_PlaySfx(NA_SE_SY_ERROR);
            EnTrt_SetupCannotBuy(play, self, 0xA3D);
        } else {
            if (self->cutsceneState == ENTRT_CUTSCENESTATE_PLAYING) {
                CutsceneManager_Stop(self->csId);
                self->cutsceneState = ENTRT_CUTSCENESTATE_STOPPED;
            }
            EnTrt_SetupBuyItemWithFanfare(play, self);
            self->drawCursor = 0;
            self->shopItemSelectedTween = 0.0f;
            item->boughtFunc(play, item);
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_FREE_BLUE_POTION);
        }
    }
}
}
