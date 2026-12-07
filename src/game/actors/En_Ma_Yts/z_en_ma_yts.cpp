/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ma_Yts/z_en_ma_yts.c. Function bodies unchanged but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d, and MM3D's third argument (-1) of Message_BombersNotebookQueueEvent; MM3D inlines every call of
 * EnMaYts_SetFaceExpression and armlink removed it (symbols/removed.csv). EnMaYts_SetupDialogueHandler is static: MM3D
 * inlines it.
 */
#include "game/actors/En_Ma_Yts/z_en_ma_yts.h"

extern "C" {

void EnMaYts_SetFaceExpression(EnMaYts* self, s16 overrideEyeTexIndex, s16 mouthTexIndex) {
    self->overrideEyeTexIndex = overrideEyeTexIndex;
    self->mouthTexIndex = mouthTexIndex;
    if (self->overrideEyeTexIndex == 0) {
        self->eyeTexIndex = 0;
    }
}

void EnMaYts_SetupStartDialogue(EnMaYts* self) {
    EnMaYts_SetFaceExpression(self, 0, 0);
    self->actionFunc = EnMaYts_StartDialogue;
}

static void EnMaYts_SetupDialogueHandler(EnMaYts* self) {
    self->actionFunc = EnMaYts_DialogueHandler;
}

void EnMaYts_StartDialogue(EnMaYts* self, PlayState* play) {
    s16 sp26 = self->actor.shape.rot.y - self->actor.yawTowardsPlayer;

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (GET_PLAYER_FORM != PLAYER_FORM_HUMAN) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_65_80)) {
                // Saying to non-human Link: "Cremia went to town."
                SET_WEEKEVENTREG(WEEKEVENTREG_65_80);
                EnMaYts_SetFaceExpression(self, 0, 0);
                Message_StartTextbox(play, 0x335F, &self->actor);
                self->textId = 0x335F;
            } else {
                // Saying to non-human Link: "Pretend you did not hear that."
                EnMaYts_SetFaceExpression(self, 4, 3);
                Message_StartTextbox(play, 0x3362, &self->actor);
                self->textId = 0x3362;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROMANI, -1);
            }
        } else if (Player_GetMask(play) != PLAYER_MASK_NONE) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_65_40)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_65_40);
                EnMaYts_SetFaceExpression(self, 0, 0);
                Message_StartTextbox(play, 0x3363, &self->actor);
                self->textId = 0x3363;
            } else {
                EnMaYts_SetFaceExpression(self, 4, 2);
                Message_StartTextbox(play, 0x3366, &self->actor);
                self->textId = 0x3366;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROMANI, -1);
            }
        } else if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_PROMISED_TO_HELP_WITH_ALIENS)) {
            EnMaYts_SetFaceExpression(self, 0, 0);
            Message_StartTextbox(play, 0x3367, &self->actor);
            self->textId = 0x3367;
        } else {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_65_20)) {
                // Saying to Grasshopper: "Cremia went to town."
                SET_WEEKEVENTREG(WEEKEVENTREG_65_20);
                EnMaYts_SetFaceExpression(self, 4, 2);
                Message_StartTextbox(play, 0x3369, &self->actor);
                self->textId = 0x3369;
            } else {
                // Saying to Grasshopper: "You're our bodyguard."
                EnMaYts_SetFaceExpression(self, 0, 0);
                Message_StartTextbox(play, 0x336C, &self->actor);
                self->textId = 0x336C;
                Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_ROMANI, -1);
            }
        }
        EnMaYts_SetupDialogueHandler(self);
    } else if (ABS_ALT(sp26) < 0x4000) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
}
