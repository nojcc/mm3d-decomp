/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c.
 * FUN_0040cc58 (0x40CC58, mm's func_80ADB924) is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Sellnuts/z_en_sellnuts.h"
#include "z3Dui.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the item is asked for when unk_340 is 0xFF (0x40CC88), where mm tests the message's state, and read by
// FUN_0046870c; a notebook event is queued when it isn't the Moon's Tear (44); and at the end the touch screen is
// changed, where mm goes on to the text 0xFF. About 25 words off: the game keeps a float of the screen's in s16
// (0x40CC68).
void FUN_0040cc58(EnSellnuts* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    u8 talkState = Message_GetState(&play->msgCtx);
    s32 itemAction;

    if (self->unk_340 == 0xFF) {
        itemAction = FUN_0046870c(play, 0);

        if (itemAction > PLAYER_IA_NONE) {
            if (itemAction == 44) {
                player->actor.textId = D_00682D5E[self->unk_33A];
                self->unk_340 = player->actor.textId;
                player->exchangeItemAction = itemAction;
                self->actionFunc = func_80ADBAB8;
            } else {
                player->actor.textId = D_00682D58[self->unk_33A];
                self->unk_340 = player->actor.textId;
                self->actionFunc = func_80ADB0D8;
                Message_BombersNotebookQueueEvent(play, 0x10B, self->unk_340);
            }
            Message_CloseTextbox(play);
        } else if (itemAction <= PLAYER_IA_MINUS1) {
            self->unk_340 = D_00682D58[self->unk_33A];
            Message_ContinueTextbox(play, self->unk_340);
            self->actionFunc = func_80ADB0D8;
            Message_BombersNotebookQueueEvent(play, 0x10B, self->unk_340);
        }
    } else if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->unk_340 == sEnSellnutsTextIds[self->unk_33A]) {
            self->unk_340 = D_00682D6A[self->unk_33A];
            Message_ContinueTextbox(play, self->unk_340);
            self->actionFunc = func_80ADB0D8;
        } else {
            UiScreenMgr::Get().ChangeScreen(gUiScreens[UI_SCREEN_9]);
            self->unk_340 = 0xFF;
            self->actionFunc = func_80ADB0D8;
        }
    }
}
#endif
}
