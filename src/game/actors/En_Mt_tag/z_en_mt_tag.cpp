/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mt_tag/z_en_mt_tag.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and
 * EnMttag_PotentiallyRestartRace, which clears the transition's unk_C535 as MM3D's other transitions do and does
 * not refill magic (mm's Magic_Add). */
#include "game/actors/En_Mt_tag/z_en_mt_tag.h"
#include "sound/seq_player_mgr.h"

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
#ifdef NON_MATCHING
// 59 words off: MM3D keeps 0 in r9 and 1 in r8 from the start (armcc b82 materialises 0 in the false-start branch),
// so the player, the constants and eventInf's base take other registers, and armcc shares play + 0x8000 between the
// countdown's stores and the minigameState check where MM3D reads it as play[0x868E]. MM3D's countdown starts at 90
// (mm's 60, for 30 frames a second); its music stops through SeqPlayerMgr::Get() with a 30-frame fade (mm's
// SEQCMD_STOP_SEQUENCE with 20), and the race music is FUN_0015d050's. The false start's shouldRestartRace is one
// store of the comparison (mm's if/else assigns true or false).
static s32 EnMttag_CheckPlayerCheatStatus(Vec3f* pos) {
    if (!CHECK_EVENTINF(EVENTINF_10)) {
        if (Math3D_PointInSquare2D(-466.0f, -386.0f, -687.0f, 193.0f, pos->x, pos->z)) {
            // The race hasn't started yet, but the player is beyond the starting line.
            return GORON_RACE_CHEAT_FALSE_START;
        }
    } else if (Math3D_PointInSquare2D(-1127.0f, -1007.0f, -867.0f, -787.0f, pos->x, pos->z)) {
        // The player is behind the goal, which normal play cannot reach.
        return GORON_RACE_CHEAT_TRYING_TO_REACH_GOAL_FROM_BEHIND;
    }
    return GORON_RACE_CHEAT_NO_CHEATING;
}

static s32 EnMttag_AreFourRaceGoronsPresent(EnMttag* self, PlayState* play) {
    Actor* actor = NULL;
    s32 i = 0;
    s32 areGoronsPresent;

    do {
        actor = SubS_FindActor(play, actor, ACTORCAT_NPC, ACTOR_EN_RG);
        if (actor != NULL) {
            self->raceGorons[i] = actor;
            i++;
        } else if ((actor == NULL) || (actor->next == NULL)) {
            break;
        }

        actor = actor->next;
    } while (i < ARRAY_COUNT(self->raceGorons));

    if (i < ARRAY_COUNT(self->raceGorons)) {
        areGoronsPresent = false;
    } else {
        areGoronsPresent = true;
    }

    return areGoronsPresent;
}

static void EnMttag_ShowFalseStartMessage(EnMttag* self, PlayState* play) {
    gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_OFF;
    Message_StartTextbox(play, 0xE95, NULL); // An entrant made a false start
    Player_SetCsActionWithHaltedActors(play, &self->actor, PLAYER_CSACTION_WAIT);
    SeqPlayerMgr::Get().StopSequence(0, 30, 1);
    self->actionFunc = EnMttag_PotentiallyRestartRace;
}

void EnMttag_RaceStart(EnMttag* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 playerCheatStatus;

    if (self->raceInitialized == true) {
        playerCheatStatus = EnMttag_CheckPlayerCheatStatus(&player->actor.world.pos);
        if (playerCheatStatus != GORON_RACE_CHEAT_NO_CHEATING) {
            self->shouldRestartRace = (playerCheatStatus == GORON_RACE_CHEAT_FALSE_START) ? true : false;

            EnMttag_ShowFalseStartMessage(self, play);
            SET_EVENTINF(EVENTINF_13);
        } else if (DECR(self->timer) == 90) {
            Interface_StartTimer(TIMER_ID_MINIGAME_2, 0);
            play->interfaceCtx.minigameState = MINIGAME_STATE_COUNTDOWN_SETUP_3;
            FUN_0015d050(NA_BGM_GORON_RACE_ASYNC);
            play->timeSeqState = TIMESEQ_REQUEST;
            player->stateFlags1 &= ~PLAYER_STATE1_20;
        } else if ((self->timer < 90) && (play->interfaceCtx.minigameState == MINIGAME_STATE_COUNTDOWN_GO)) {
            self->timer = 0;
            SET_EVENTINF(EVENTINF_10);
            self->actionFunc = EnMttag_Race;
        }
    } else if (EnMttag_AreFourRaceGoronsPresent(self, play)) {
        self->raceInitialized = true;
    }
}
#endif
}
