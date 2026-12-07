/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mt_tag/z_en_mt_tag.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and
 * EnMttag_PotentiallyRestartRace, which clears the transition's unk_C535 as MM3D's other transitions do and does
 * not refill magic (mm's Magic_Add). */
#include "game/actors/En_Mt_tag/z_en_mt_tag.h"

extern "C" {

void EnMttag_ShowCantWinMessage(EnMttag* self, PlayState* play) {
    Message_StartTextbox(play, 0xE97, NULL); // You can't win now...
    Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);
    self->actionFunc = EnMttag_HandleCantWinChoice;
}

void EnMttag_WaitForIntroCutsceneToEnd(EnMttag* self, PlayState* play) {
    if (CutsceneManager_GetCurrentCsId() != self->actor.csId) {
        SET_WEEKEVENTREG(WEEKEVENTREG_12_02);
        self->actionFunc = EnMttag_RaceStart;
    }
}
void EnMttag_PotentiallyRestartRace(EnMttag* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (((talkState == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) || (talkState == TEXT_STATE_CLOSING)) {
        if (self->shouldRestartRace) {
            play->nextEntrance = ENTRANCE(GORON_RACETRACK, 1);

            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE)) {
                // Spring
                gCommonData.nextCutsceneIndex = 0xFFF0;
            } else {
                // Winter
                gCommonData.nextCutsceneIndex = 0;
            }

            play->transitionTrigger = TRANS_TRIGGER_START;
            play->transitionType = TRANS_TYPE_FADE_BLACK;
            play->unk_C535 = 0;
            gCommonData.nextTransitionType = TRANS_TYPE_FADE_BLACK;
            Message_CloseTextbox(play);
            Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);

            CLEAR_EVENTINF(EVENTINF_10);
            CLEAR_EVENTINF(EVENTINF_11);
            CLEAR_EVENTINF(EVENTINF_12);
            CLEAR_EVENTINF(EVENTINF_13);
            gCommonData.save.eventInf[2] =
                ((gCommonData.save.eventInf[2] & 0xF) + 1) | (gCommonData.save.eventInf[2] & 0xF0);
        } else {
            EnMttag_ExitRace(play, TRANS_TYPE_FADE_BLACK, TRANS_TYPE_FADE_BLACK);
        }
        Actor_Kill(&self->actor);
    }
}
#ifdef NON_MATCHING
// 5 words off: after Player_SetCsActionWithHaltedActors MM3D loads eventInf into r2 and the timer's address into r1,
// where this swaps the two. The timer is 150 frames, mm's 100.
void EnMttag_HandleCantWinChoice(EnMttag* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_CHOICE) && Message_ShouldAdvance(play)) {
        if (Message_GetChoiceIndex() != 0) {
            // Exit the race
            Audio_PlaySfx_MessageCancel();
            gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_OFF;
            EnMttag_ExitRace(play, TRANS_TYPE_FADE_BLACK, TRANS_TYPE_FADE_BLACK);
            CLEAR_EVENTINF(EVENTINF_13);
            SET_EVENTINF(EVENTINF_12);
            Actor_Kill(&self->actor);
            return;
        }

        // Keep racing
        Audio_PlaySfx_MessageDecide();
        Message_CloseTextbox(play);
        Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_END);
        CLEAR_EVENTINF(EVENTINF_13);
        self->timer = 150;
        self->actionFunc = EnMttag_Race;
    }
}
#endif
}
