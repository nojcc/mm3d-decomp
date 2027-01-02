/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zob/z_en_zob.c.
 * FUN_00585118 (0x585118) is mm's func_80BA0374. `this` is `self`. MM3D's: EnZob_ChangeAnim takes the morph frames; the
 * choice's text id is a switch's value, compared as armcc compares one (0x585228), where mm tests it in the if; before
 * the message of 0x1207 is closed come FUN_00606b1c on its window (0x5853D0) and Play_UiUpdated (0x5853DC); and the
 * player's flag is set before ocarinaInteractionActor (0x585400). */
#include "game/actors/En_Zob/z_en_zob.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063d0f4.h"

extern "C" {

void FUN_00585118(EnZob* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    func_80B9F86C(self);

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_CHOICE:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x1205:
                        switch (Message_GetChoiceIndex()) {
                            case 0:
                                Audio_PlaySfx_MessageDecide();
                                Message_ContinueTextbox(play, 0x1207);
                                EnZob_ChangeAnim(self, ENZOB_ANIM_2, ANIMMODE_ONCE, -5.0f);
                                break;

                            case 1:
                                Audio_PlaySfx_MessageCancel();
                                Message_ContinueTextbox(play, 0x1206);
                                break;
                        }
                        break;
                }
            }
            break;

        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x11F8:
                        SET_WEEKEVENTREG(WEEKEVENTREG_30_02);
                        Message_ContinueTextbox(play, 0x11F9);
                        break;

                    case 0x11F9:
                        Message_CloseTextbox(play);
                        self->actionFunc = FUN_00589270;
                        self->unk_304 = 0;
                        EnZob_ChangeAnim(self, ENZOB_ANIM_6, ANIMMODE_ONCE, -5.0f);
                        self->unk_2F4 &= ~1;
                        break;

                    case 0x11FB:
                    case 0x11FC:
                    case 0x11FF:
                    case 0x1201:
                    case 0x1203:
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    case 0x11FD:
                        self->unk_304 = 3;
                        EnZob_ChangeAnim(self, ENZOB_ANIM_4, ANIMMODE_ONCE, -5.0f);
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    case 0x11FE:
                        self->unk_304 = 1;
                        EnZob_ChangeAnim(self, ENZOB_ANIM_3, ANIMMODE_LOOP, -5.0f);
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    case 0x11FA:
                    case 0x1200:
                    case 0x1202:
                    case 0x1204:
                    case 0x1206:
                    case 0x120F:
                    case 0x1210:
                    case 0x1215:
                        Message_CloseTextbox(play);
                        self->actionFunc = FUN_00589270;
                        self->unk_304 = 0;
                        EnZob_ChangeAnim(self, ENZOB_ANIM_6, ANIMMODE_ONCE, -5.0f);
                        self->unk_2F4 &= ~1;
                        self->unk_2F4 |= 2;
                        break;

                    case 0x1207:
                        FUN_00606b1c(MessageMgr_Get()->window, 0);
                        Play_UiUpdated(play);
                        Message_CloseTextbox(play);
                        self->actionFunc = func_80BA0318;
                        player->stateFlags3 |= PLAYER_STATE3_20;
                        player->ocarinaInteractionActor = &self->actor;
                        break;
                }
            }
            break;
    }
}
}
