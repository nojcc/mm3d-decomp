/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Aob_01/z_en_aob_01.c. Function bodies unchanged but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d, and MM3D's CutsceneManager_Queue, which takes a second argument (1; include/functions.h).
 * EnAob01_Race_DogHasReachedNextCutsceneTrigger and EnAob01_Race_CurrentCutsceneHasEnded are static: MM3D inlines
 * them.
 * EnAob01_BeforeRace_RespondToPlayAgainQuestion reads the choice with Message_GetChoiceIndex (mm:
 * play->msgCtx.choiceIndex), closes the message with FUN_001d17fc (mm: msgMode = MSGMODE_TEXT_CLOSING and
 * stateTimer = 4), and after either answer calls Message_BombersNotebookQueueEvent(play, 26, textId), which mm
 * does not. EnAob01's textId and stateFlags sit next to each other at 0xBF0 (mm: 0x210 and 0x2D2).
 */
#include "game/actors/En_Aob_01/z_en_aob_01.h"

extern "C" {

void EnAob01_Race_SkipNonRaceCutscene(EnAob01* self, PlayState* play) {
    CutsceneManager_Stop(self->csId);
    self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
    self->actionFunc = EnAob01_Race_StartCutscene;
}

static s32 EnAob01_Race_DogHasReachedNextCutsceneTrigger(EnAob01* self, PlayState* play) {
    Actor* npc = play->actorCtx.actorLists[ACTORCAT_NPC].head;

    while (npc != NULL) {
        if ((npc->id == ACTOR_EN_RACEDOG) &&
            (CutsceneManager_GetCutsceneCustomValue(self->csId) == ((EnRacedog*)npc)->currentPoint)) {
            CutsceneManager_Stop(self->csId);
            self->dogToFollow = npc;
            self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
            return true;
        }
        npc = npc->next;
    }

    return false;
}

static s32 EnAob01_Race_CurrentCutsceneHasEnded(EnAob01* self) {
    if ((CutsceneManager_GetLength(self->csId) > 0) && (CutsceneManager_GetCurrentCsId() != self->csId)) {
        self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
        return true;
    }
    return false;
}

void EnAob01_Race_HandleRaceCutscene(EnAob01* self, PlayState* play) {
    if (EnAob01_Race_DogHasReachedNextCutsceneTrigger(self, play) || EnAob01_Race_CurrentCutsceneHasEnded(self)) {
        CutsceneManager_Queue(self->csId, 1);
        self->actionFunc = EnAob01_Race_StartCutscene;
    }
}

void EnAob01_BeforeRace_RespondToPlayAgainQuestion(EnAob01* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (talkState == TEXT_STATE_CHOICE) {
        if (Message_ShouldAdvance(play)) {
            switch (Message_GetChoiceIndex()) {
                case 0:
                    if (gCommonData.save.rupees < 10) {
                        Audio_PlaySfx(NA_SE_SY_ERROR);
                        self->textId = 0x3524; // You can't play if you can't pay!
                        Message_StartTextbox(play, self->textId, &self->actor);
                    } else {
                        Audio_PlaySfx_MessageDecide();
                        self->stateFlags |= ENAOB01_FLAG_PLAYER_TOLD_TO_PICK_A_DOG;
                        self->stateFlags |= ENAOB01_FLAG_CONVERSATION_OVER;
                        self->textId = 0x3522; // Bring me the fastest dog!
                        Message_StartTextbox(play, self->textId, &self->actor);
                        self->actionFunc = EnAob01_BeforeRace_Talk;
                    }
                    break;

                case 1:
                    Audio_PlaySfx_MessageCancel();
                    self->textId = 0x3535; // Really?
                    Message_StartTextbox(play, self->textId, &self->actor);
                    break;
            }
            Message_BombersNotebookQueueEvent(play, 26, self->textId);
        }
    } else if ((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        FUN_001d17fc(MessageMgr_Get()->window, 1);
        self->textId = 0;
        self->actionFunc = EnAob01_BeforeRace_Idle;
    }
}

void EnAob01_AfterRace_AfterGivingReward(EnAob01* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (((talkState == TEXT_STATE_EVENT) || (talkState == TEXT_STATE_DONE)) && Message_ShouldAdvance(play)) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED)) {
            CLEAR_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_TIME_PASSED);
        }

        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_WAIT)) {
            CLEAR_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_WAIT);
        }

        self->textId = 0;
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 400.0f, PLAYER_IA_MINUS1);
        SET_EVENTINF_DOG_RACE_STATE(EVENTINF_DOG_RACE_STATE_NOT_STARTED);
        self->actionFunc = EnAob01_AfterRace_AskToPlayAgain;
    }
}
}
