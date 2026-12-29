/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fsn/z_en_fsn.c.
 * EnFsn_MakeOffer (FUN_00298160). `this` is `self`; the next actions are FUN_002dd480 and FUN_003ce5cc. MM3D's: the
 * choice is read through its getter, the text is closed by FUN_001d17fc, and any other price becomes 5 and gives a blue
 * rupee (0x298254). The items 0x03 and 0x05 are mm's GI_RUPEE_10 and GI_RUPEE_PURPLE. */
#include "game/actors/En_Fsn/z_en_fsn.h"

extern "C" {

void FUN_00298160(EnFsn* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);
    Player* player = GET_PLAYER(play);

    if (talkState == TEXT_STATE_CHOICE && Message_ShouldAdvance(play)) {
        switch (Message_GetChoiceIndex()) {
            case 0:
                Audio_PlaySfx_MessageDecide();
                FUN_001d17fc(MessageMgr_Get()->window, 1);
                if (self->cutsceneState == ENFSN_CUTSCENESTATE_PLAYING) {
                    CutsceneManager_Stop(self->csId);
                    self->cutsceneState = ENFSN_CUTSCENESTATE_STOPPED;
                }
                switch (self->price) {
                    case 5:
                        self->getItemId = GI_RUPEE_BLUE;
                        break;

                    case 10:
                        self->getItemId = 0x03;
                        break;

                    case 20:
                        self->getItemId = GI_RUPEE_RED;
                        break;

                    case 50:
                        self->getItemId = 0x05;
                        break;

                    case 200:
                        self->getItemId = GI_RUPEE_HUGE;
                        break;

                    default:
                        self->price = 5;
                        self->getItemId = GI_RUPEE_BLUE;
                        break;
                }
                self->actionFunc = FUN_002dd480;
                break;

            case 1:
                Audio_PlaySfx_MessageCancel();
                player->exchangeItemAction = PLAYER_IA_NONE;
                self->actionFunc = FUN_003ce5cc;
                break;
        }
    }
}
}
