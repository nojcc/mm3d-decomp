/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma4/z_en_ma4.c.
 * EnMa4_HorsebackGameWait is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Ma4/z_en_ma4.h"
#include "sound/seq_player_mgr.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D keeps the last count in the play state, and mm's two sequence commands are StopSequence and FUN_0015d050.
// About 46 words off: the game holds the address of the count (0x39E4A0).
static void EnMa4_HorsebackGameCheckPlayerInteractions(EnMa4* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0x336E, &self->actor);
        self->actionFunc = FUN_004da640;
    } else if (gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] < SECONDS_TO_TIMER(115)) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}

static void EnMa4_SetupHorsebackGameEnd(EnMa4* self, PlayState* play) {
    CLEAR_WEEKEVENTREG(WEEKEVENTREG_08_01);
    self->actionFunc = EnMa4_HorsebackGameEnd;
    SeqPlayerMgr::Get().StopSequence(SEQ_PLAYER_BGM_MAIN, 0, 1);
    FUN_0015d050(NA_BGM_HORSE_GOAL);
}

void EnMa4_HorsebackGameWait(EnMa4* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->stateFlags3 |= PLAYER_STATE3_400;
    EnMa4_HorsebackGameCheckPlayerInteractions(self, play);

    if (play->sMa4PoppedBalloonCounter != self->poppedBalloonCounter) {
        play->sMa4PoppedBalloonCounter = self->poppedBalloonCounter;
        play->interfaceCtx.minigamePoints = 1;
    }

    if ((gCommonData.timerCurTimes[TIMER_ID_MINIGAME_2] >= SECONDS_TO_TIMER(120)) ||
        (self->poppedBalloonCounter == 10)) {
        gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_6;
        EnMa4_SetupHorsebackGameEnd(self, play);
        play->sMa4PoppedBalloonCounter = 0;
    }
}
#endif
}
