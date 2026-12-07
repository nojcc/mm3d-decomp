/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma_Yto/z_en_ma_yto.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the FALLTHROUGH
 * attribute macro, which is a comment here. EnMaYto_SetupDinnerWait: ACTOR_EN_MA_YTS is MM3D's id, and
 * func_80B90E50 is static (MM3D inlines it). */
#include "game/actors/En_Ma_Yto/z_en_ma_yto.h"

extern "C" {

void EnMaYto_KeepLookingForRomani(EnMaYto* self, PlayState* play) {
    if (EnMaYto_TryFindRomani(self, play) == 2) {
        EnMaYto_ChooseAction(self, play);
    }
}

s32 EnMaYto_HasSpokenToPlayer(void) {
    switch (CURRENT_DAY) {
        case 3:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_10)) {
                return true;
            }
            // fallthrough
        case 2:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_08)) {
                return true;
            }
            // fallthrough
        case 1:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_13_04)) {
                return true;
            }
            break;

        default:
            break;
    }
    return false;
}

static void EnMaYto_SetFaceExpression(EnMaYto* self, s16 overrideEyeTexIndex, s16 mouthIndex) {
    self->overrideEyeTexIndex = overrideEyeTexIndex;
    self->mouthTexIndex = mouthIndex;
}

static void EnMaYto_SetupPostMilkRunWaitDialogueEnd(EnMaYto* self) {
    self->actionFunc = EnMaYto_PostMilkRunWaitDialogueEnd;
}

static void EnMaYto_SetupAfterMilkRunDialogueHandler(EnMaYto* self) {
    self->actionFunc = EnMaYto_AfterMilkRunDialogueHandler;
}

// MM3D queues a notebook event of its own, 0x112 with the text 0x33C0, before the failed run's textbox.
void EnMaYto_AfterMilkRunInit(EnMaYto* self, PlayState* play) {
    self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;

        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_ESCORTED_CREMIA)) {
            Message_StartTextbox(play, 0x33C1, &self->actor);
            self->textId = 0x33C1;
        } else {
            // Failed milk minigame
            EnMaYto_SetFaceExpression(self, 5, 2);
            Message_BombersNotebookQueueEvent(play, 0x112, 0x33C0);
            Message_StartTextbox(play, 0x33C0, &self->actor);
            self->textId = 0x33C0;
            SET_WEEKEVENTREG(WEEKEVENTREG_14_01);
            self->unk310 = 4;
            EnMaYto_SetupPostMilkRunWaitDialogueEnd(self);
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CREMIA, -1);
            return;
        }

        EnMaYto_SetupAfterMilkRunDialogueHandler(self);
    } else {
        Actor_OfferTalk(&self->actor, play, 200.0f);
    }
}

static void func_80B90E50(EnMaYto* self, s16 arg1) {
    EnMaYts* romani = (EnMaYts*)self->actor.child;

    if ((romani != NULL) && (romani->actor.id == ACTOR_EN_MA_YTS)) {
        romani->unk_F2E = arg1;
    }
}

void EnMaYto_SetupDinnerWait(EnMaYto* self) {
    if ((CURRENT_DAY == 1) || CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
        func_80B90E50(self, 0);
        self->unk31E = 0;
    } else {
        func_80B90E50(self, 2);
        self->unk31E = 2;
    }

    EnMaYto_InitFaceExpression(self);
    self->actionFunc = EnMaYto_DinnerWait;
}
}
