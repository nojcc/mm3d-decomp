/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Az/z_en_az.c. `this` is `self`.
 * FUN_002564c4 (0x2564C4) is mm's func_80A97AB4. func_80A94AB8 and func_80A979DC are static: MM3D inlines them.
 * MM3D's differences:
 * - the message is paused by FUN_00606b1c on its window (0x256624), and the sequence is forced through FUN_0026991c
 *   with 0x1000025 (0x256630);
 * - after the cancel sound, an event of the Bombers' Notebook is queued: 0x12A unless week event 23_80 is set
 *   (0x2565F0), else 0x12B unless 25_01 is set (0x2565FC);
 * - func_80A94AB8 also clears PlayState.unk_C535 (0x256594). */
#include "game/actors/En_Az/z_en_az.h"

extern "C" {

static void func_80A94AB8(EnAz* self, PlayState* play, s32 spawnIndex) {
    play->nextEntrance = Entrance_CreateFromSpawn(spawnIndex);
    gCommonData.nextCutsceneIndex = 0;
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->transitionType = TRANS_TYPE_FADE_WHITE;
    play->unk_C535 = 0;
    gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
}

static void func_80A979DC(EnAz* self, PlayState* play) {
    self->actionFunc = FUN_0021296c;
}

void FUN_002564c4(EnAz* self, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_NONE:
            Message_StartTextbox(play, 0x10D7, NULL);
            break;

        case TEXT_STATE_CHOICE:
        case TEXT_STATE_EVENT:
        case TEXT_STATE_DONE:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x10D7:
                        Message_ContinueTextbox(play, 0x10D8);
                        break;

                    case 0x10D8:
                        if (Message_GetChoiceIndex() == 0) {
                            Audio_PlaySfx_MessageDecide();
                            FUN_00606b1c(MessageMgr_Get()->window, 1);
                            FUN_0026991c(0x1000025);
                            func_80A94AB8(self, play, 1);
                            func_80A979DC(self, play);
                        } else {
                            Audio_PlaySfx_MessageCancel();
                            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_24_04)) {
                                CLEAR_WEEKEVENTREG(WEEKEVENTREG_24_04);
                            }
                            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_23_80)) {
                                Message_BombersNotebookQueueEvent(play, 0x12A, 0x10D9);
                            } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_25_01)) {
                                Message_BombersNotebookQueueEvent(play, 0x12B, 0x10D9);
                            }
                            Message_ContinueTextbox(play, 0x10D9);
                        }
                        break;

                    case 0x10D9:
                        func_80A94AB8(self, play, 0);
                        func_80A979DC(self, play);
                        break;

                    default:
                        break;
                }
            }
            break;

        case TEXT_STATE_NEXT:
        case TEXT_STATE_CLOSING:
        default:
            break;
    }
}
}
