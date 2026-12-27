/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Fsn/z_en_fsn.c.
 * EnFsn_StartBuying. `this` is `self`. EnFsn_HandleLookToShopkeeperBuyingCutscene is static: MM3D inlines it both
 * times. MM3D's: the helper compares csId with lookToShopkeeperBuyingCsId, mm the other way round (0x2DD154, 0x2DD26C);
 * CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0x2DD1AC, 0x2DD190); and after text 0x29CE
 * the touch screen changes to UI_SCREEN_9, where mm opens text 0xFF (0x2DD2FC to 0x2DD358). */
#include "z3Dui.h"
#include "game/actors/En_Fsn/z_en_fsn.h"

extern "C" {

static void EnFsn_HandleLookToShopkeeperBuyingCutscene(EnFsn* self) {
    if ((self->cutsceneState == ENFSN_CUTSCENESTATE_PLAYING) && (self->csId != self->lookToShopkeeperBuyingCsId) &&
        (self->actor.textId == 0x29CE)) {
        CutsceneManager_Stop(self->csId);
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        self->csId = self->lookToShopkeeperBuyingCsId;
        CutsceneManager_Queue(self->csId, 1);
        self->cutsceneState = ENFSN_CUTSCENESTATE_WAITING;
    } else if (self->cutsceneState == ENFSN_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_Start(self->csId, &self->actor);
            self->cutsceneState = ENFSN_CUTSCENESTATE_PLAYING;
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
}

void EnFsn_StartBuying(EnFsn* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);
    Player* player = GET_PLAYER(play);

    EnFsn_HandleLookToShopkeeperBuyingCutscene(self);
    if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        switch (self->actor.textId) {
            case 0x29CC:
                self->actor.textId = 0x29CD;
                Message_StartTextbox(play, self->actor.textId, &self->actor);
                break;

            case 0x29CD:
                self->actor.textId = 0x29CE;
                EnFsn_HandleLookToShopkeeperBuyingCutscene(self);
                Message_StartTextbox(play, self->actor.textId, &self->actor);
                break;

            case 0x29CE:
                UiScreenMgr::Get().ChangeScreen(gUiScreens[UI_SCREEN_9]);
                self->actionFunc = FUN_002dcf8c;
                break;

            case 0x29CF:
                player->exchangeItemAction = PLAYER_IA_NONE;
                self->actionFunc = FUN_003ce5cc;
                break;

            default:
                break;
        }
    }
}
}
