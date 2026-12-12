/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma_Yto/z_en_ma_yto.c.
 * EnMaYto_PostMilkRunExplainReward in its own unit: the file it would join already inlines
 * EnMaYto_SetFaceExpression, and a second caller there would outline it. The face expression and the
 * dialogue-end setup are inlined. Message_BombersNotebookQueueEvent takes MM3D's third argument, -1.
 * The notebook event numbers are MM3D's. */
#include "game/actors/En_Ma_Yto/z_en_ma_yto.h"

extern "C" {

#ifdef NON_MATCHING
// 42 words off, five short. Both branches set the same face, so the stores are hoisted above the unk310 test; the
// game repeats them in each branch. The notebook event numbers are MM3D's and the queue's third argument is -1.
static void EnMaYto_SetFaceExpression(EnMaYto* self, s16 overrideEyeTexIndex, s16 mouthIndex) {
    self->overrideEyeTexIndex = overrideEyeTexIndex;
    self->mouthTexIndex = mouthIndex;
}

static void EnMaYto_SetupPostMilkRunWaitDialogueEnd(EnMaYto* self) {
    self->actionFunc = EnMaYto_PostMilkRunWaitDialogueEnd;
}

void EnMaYto_PostMilkRunExplainReward(EnMaYto* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (self->unk310 == 1) {
            EnMaYto_SetFaceExpression(self, 0, 1);
            Message_StartTextbox(play, 0x33C3, &self->actor);
            self->textId = 0x33C3;
            SET_WEEKEVENTREG(WEEKEVENTREG_14_01);
            self->unk310 = 3;
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_ROMANIS_MASK, -1);
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_ESCORTED_CREMIA, -1);
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
            EnMaYto_SetupPostMilkRunWaitDialogueEnd(self);
        } else {
            EnMaYto_SetFaceExpression(self, 0, 1);
            Message_StartTextbox(play, 0x33D0, &self->actor);
            self->textId = 0x33D0;
            SET_WEEKEVENTREG(WEEKEVENTREG_14_01);
            self->unk310 = 3;
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
            EnMaYto_SetupPostMilkRunWaitDialogueEnd(self);
        }
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 200.0f, PLAYER_IA_MINUS1);
    }
}
#endif
}
