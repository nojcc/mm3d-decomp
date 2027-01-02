/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kujiya/z_en_kujiya.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's timings:
 * EnKujiya_TurnToOpen waits 30 frames (mm's 20) and its cutscene calls take a second argument.
 * FUN_0042c36c (0x42C36C) is mm's EnKujiya_Wait, with EnKujiya_CheckBoughtTicket, EnKujiya_SetupTalk and
 * EnKujiya_SetupTurnToOpen static: MM3D inlines them. MM3D's: two texts also queue Bombers' Notebook event 23
 * (0x42C42C, 0x42C4E8), the shop turns to open at a yaw of -0xAAA where mm has 0 (0x42C564), and the talk offer reaches
 * 130 (mm's 100, 0x42C574). */
#include "game/actors/En_Kujiya/z_en_kujiya.h"

extern "C" {

static s32 EnKujiya_CheckBoughtTicket(void) {
    switch (CURRENT_DAY) {
        case 1:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_33_10)) {
                return true;
            }
            break;

        case 2:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_33_20)) {
                return true;
            }
            break;

        case 3:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_33_40)) {
                return true;
            }
            break;

        default:
            break;
    }
    return false;
}

static void EnKujiya_SetupTalk(EnKujiya* self) {
    self->actionFunc = FUN_0039d464;
}

static void EnKujiya_SetupTurnToOpen(EnKujiya* self) {
    self->timer = 0;
    self->actionFunc = EnKujiya_TurnToOpen;
}

void FUN_0042c36c(EnKujiya* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if ((CURRENT_TIME >= CLOCK_TIME(6, 0)) && (CURRENT_TIME < CLOCK_TIME(18, 0))) {
            if (EnKujiya_CheckBoughtTicket()) {
                Message_StartTextbox(play, 0x2B61, &self->actor);
                self->textId = 0x2B61; // Come back tomorrow
                Message_BombersNotebookQueueEvent(play, 23, 0x2B61);
            } else {
                Message_StartTextbox(play, 0x2B5C, &self->actor);
                self->textId = 0x2B5C; // Pick 3 numbers
            }
        } else if (EnKujiya_CheckBoughtTicket()) {
            Message_StartTextbox(play, 0x2B64, &self->actor);
            self->textId = 0x2B64; // Announce winning numbers
        } else {
            Message_StartTextbox(play, 0x2B63, &self->actor);
            self->textId = 0x2B63; // Exchanging winning tickets
            Message_BombersNotebookQueueEvent(play, 23, 0x2B63);
        }

        EnKujiya_SetupTalk(self);
    } else if ((CURRENT_TIME >= CLOCK_TIME(18, 0)) && EnKujiya_CheckBoughtTicket() &&
               (self->actor.shape.rot.y == -0xAAA)) {
        EnKujiya_SetupTurnToOpen(self);
    } else if (self->actor.xzDistToPlayer < 130.0f) {
        Actor_OfferTalk(&self->actor, play, 130.0f);
    }
}

void EnKujiya_FinishGivePrize(EnKujiya* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_DONE) && Message_ShouldAdvance(play)) {
        EnKujiya_SetupWait(self);
    }
}

void EnKujiya_TurnToOpen(EnKujiya* self, PlayState* play) {
    if (self->actor.csId != CS_ID_NONE) {
        if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        } else {
            CutsceneManager_Queue(self->actor.csId, 1);
        }
    }

    if (!Math_SmoothStepToS(&self->actor.shape.rot.y, 0x7555, 0xA, 0x16C, 0x16C)) {
        if (self->timer > 30) {
            if (CutsceneManager_GetCurrentCsId() == self->actor.csId) {
                CutsceneManager_Stop(self->actor.csId);
            }
            EnKujiya_SetupWait(self);
        } else {
            self->timer++;
        }
    } else {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_WINDMILL_LEVEL);
    }
}
}
